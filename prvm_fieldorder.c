/*
Copyright (C) 2026 xonotic-rs contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.
*/

/*
prvm_fieldorder.c (xonotic-rs): renumbers a client program's entity fields at load so the fields read together
sit in the same cache lines. Each entity's fields are one record (2640 fields, 10.5 KB, in csprogs), far too
large to stay in the cache, so which fields share a 64-byte line decides how many misses a loop over entities
costs.

prvm_fieldorder 1: VM_CL_R_AddEntities reads drawmask, predraw and think (nextthink when think is set) of all
~3000 CSQC entities every frame; upstream they sit in two lines. Think and nextthink are swapped with two plain
fields of the 16-byte block holding drawmask and predraw.
Tried and dropped: also ordering all other fields by how many statements read them was 6% slower, because
upstream declaration order already keeps fields that are used together (same module) in the same lines.

QuakeC only copies, compares and dereferences field references, so renumbering every field reference the same
way cannot change behaviour. Nothing changes when a check fails: a field is missing or is part of a vector, or
an untyped constant holds a slot number that moves, so it can't be told apart from a field reference.
*/
#include "quakedef.h"
#include "progsvm.h"
#include "prvm_fieldorder.h"

cvar_t prvm_fieldorder = {CF_CLIENT, "prvm_fieldorder", "1", "xonotic-rs: group the entity fields the engine reads every frame (think, nextthink, predraw, drawmask) in one cache line when a client program loads; no visible change, 0 = upstream layout"};

void PRVM_FieldOrder_Init(void)
{
	Cvar_RegisterVariable(&prvm_fieldorder);
}

static int FieldOrder_Find(prvm_prog_t *prog, const char *name, int *type)
{
	int i;
	for (i = 0; i < prog->numfielddefs; i++)
	{
		const char *n = PRVM_GetString(prog, prog->fielddefs[i].s_name);
		if (n && !strcmp(n, name))
		{
			*type = prog->fielddefs[i].type & ~DEF_SAVEGLOBAL;
			return prog->fielddefs[i].ofs;
		}
	}
	return -1;
}

/// group[slot] = first slot of the field the slot belongs to (vectors span 3 slots, everything else 1)
static int *FieldOrder_Groups(prvm_prog_t *prog)
{
	int i, n = prog->entityfields;
	int *group = (int *)Mem_Alloc(tempmempool, n * sizeof(int));
	for (i = 0; i < n; i++)
		group[i] = i;
	for (i = 0; i < prog->numfielddefs; i++)
	{
		int o = prog->fielddefs[i].ofs;
		if ((prog->fielddefs[i].type & ~DEF_SAVEGLOBAL) == ev_vector && o > 0 && o + 2 < n)
			group[o + 1] = group[o + 2] = group[o];
	}
	return group;
}

static qbool FieldOrder_Single(const int *group, int n, int slot)
{
	return slot > 0 && slot < n && group[slot] == slot && (slot + 1 >= n || group[slot + 1] != slot);
}

/// swap think/nextthink into the 16-byte block of drawmask/predraw; false when not possible
static qbool FieldOrder_PlanSwap(prvm_prog_t *prog, const int *group, int *map)
{
	int t, think, nextthink, predraw, drawmask, block, i, k = 0, nswap = 0, n = prog->entityfields;
	int from[2], to[2];
	think = FieldOrder_Find(prog, "think", &t);
	nextthink = FieldOrder_Find(prog, "nextthink", &t);
	predraw = FieldOrder_Find(prog, "predraw", &t);
	drawmask = FieldOrder_Find(prog, "drawmask", &t);
	if (think < 0 || nextthink < 0 || predraw < 0 || drawmask < 0)
		return false;
	if (!FieldOrder_Single(group, n, think) || !FieldOrder_Single(group, n, nextthink) || !FieldOrder_Single(group, n, predraw) || !FieldOrder_Single(group, n, drawmask))
		return false;
	block = drawmask & ~3;
	if ((predraw & ~3) != block)
		return false;
	for (i = 0; i < 2; i++)
	{
		int f = i ? nextthink : think;
		if ((f & ~3) != block)
			from[nswap++] = f;
	}
	for (i = block; i < block + 4 && k < nswap; i++)
		if (i != drawmask && i != predraw && i != think && i != nextthink && FieldOrder_Single(group, n, i))
			to[k++] = i;
	if (k < nswap || !nswap)
		return false;
	for (i = 0; i < n; i++)
		map[i] = i;
	for (i = 0; i < nswap; i++)
	{
		map[from[i]] = to[i];
		map[to[i]] = from[i];
	}
	return true;
}

void PRVM_FieldOrder_Apply(prvm_prog_t *prog)
{
	int i, n = prog->entityfields;
	int *map, *inv, *group;
	unsigned char *isfieldglobal;
	qbool ok;

	prog->fieldorder_map = prog->fieldorder_inv = NULL;
	prog->fieldorder_isref = NULL;
	if (!prvm_fieldorder.integer || prog != CLVM_prog || n < 16)
		return;

	group = FieldOrder_Groups(prog);
	map = (int *)Mem_Alloc(prog->progs_mempool, n * sizeof(int));
	ok = FieldOrder_PlanSwap(prog, group, map);
	Mem_Free(group);
	if (!ok)
	{
		Mem_Free(map);
		return;
	}

	// every global holding a field reference: field-typed defs, gmqcc's '.name' defs, and initialised
	// constants used as the field operand of a load or address
	isfieldglobal = (unsigned char *)Mem_Alloc(prog->progs_mempool, prog->numglobals);
	for (i = 0; i < prog->numglobaldefs; i++)
	{
		const char *name = PRVM_GetString(prog, prog->globaldefs[i].s_name);
		int ofs = prog->globaldefs[i].ofs;
		if (ofs >= 0 && ofs < prog->numglobals && ((prog->globaldefs[i].type & ~DEF_SAVEGLOBAL) == ev_field || (name && name[0] == '.')))
			isfieldglobal[ofs] = 1;
	}
	for (i = 0; i < prog->numstatements; i++)
	{
		mstatement_t *st = prog->statements + i;
		if (st->op >= OP_LOAD_F && st->op <= OP_ADDRESS && st->operand[1] >= 0 && st->operand[1] < prog->numglobals && prog->globals.ip[st->operand[1]])
			isfieldglobal[st->operand[1]] = 1;
	}
	// refuse when an untyped constant holds a slot number that moves: it might be a field reference
	{
		unsigned char *typed = (unsigned char *)Mem_Alloc(tempmempool, prog->numglobals);
		qbool ambiguous = false;
		for (i = 0; i < prog->numglobaldefs; i++)
			if (prog->globaldefs[i].ofs >= 0 && prog->globaldefs[i].ofs < prog->numglobals)
				typed[prog->globaldefs[i].ofs] = 1;
		for (i = 0; i < prog->numglobals && !ambiguous; i++)
		{
			int v = prog->globals.ip[i];
			if (!isfieldglobal[i] && !typed[i] && v > 0 && v < n && map[v] != v)
				ambiguous = true;
		}
		Mem_Free(typed);
		if (ambiguous)
		{
			Con_DPrintf("%s: entity fields left in upstream order (ambiguous constant)\n", prog->name);
			Mem_Free(isfieldglobal);
			Mem_Free(map);
			return;
		}
	}

	for (i = 0; i < prog->numglobals; i++)
		if (isfieldglobal[i] && prog->globals.ip[i] > 0 && prog->globals.ip[i] < n)
			prog->globals.ip[i] = map[prog->globals.ip[i]];
	for (i = 0; i < prog->numfielddefs; i++)
		if (prog->fielddefs[i].ofs < (unsigned int)n)
			prog->fielddefs[i].ofs = map[prog->fielddefs[i].ofs];

	// kept for prvm_statehash, which hashes the upstream layout
	inv = (int *)Mem_Alloc(prog->progs_mempool, n * sizeof(int));
	for (i = 0; i < n; i++)
		inv[map[i]] = i;
	prog->fieldorder_map = map;
	prog->fieldorder_inv = inv;
	prog->fieldorder_isref = isfieldglobal;
	Con_DPrintf("%s: think/nextthink/predraw/drawmask grouped in one cache line\n", prog->name);
}

void PRVM_FieldOrder_Free(prvm_prog_t *prog)
{
	// all live in progs_mempool, freed with it
	prog->fieldorder_map = prog->fieldorder_inv = NULL;
	prog->fieldorder_isref = NULL;
}
