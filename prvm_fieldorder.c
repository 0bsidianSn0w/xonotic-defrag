/*
prvm_fieldorder.c (xonotic-rs): moves a few entity fields that the engine reads for every entity every frame
next to each other, so each entity costs one cache miss instead of several.

Each entity's fields are one record (2640 fields, 10.5 KB, in csprogs), far too large to stay in the cache.
VM_CL_R_AddEntities reads drawmask, predraw and think (nextthink when think is set) of all ~3000 CSQC entities
every frame; upstream they sit in two different 64-byte lines. This swaps think and nextthink with two plain
fields that share an aligned 16-byte block with drawmask and predraw.

QuakeC only copies, compares and dereferences field references, so renumbering every field reference the same
way cannot change behaviour. The swap is skipped (nothing changes) when any check fails: a field is missing or
is part of a vector, or an untyped constant holds one of the slot numbers involved, so it cannot be told apart
from a field reference.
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

/// true when slot is a whole field on its own: no vector covers it
static qbool FieldOrder_Single(prvm_prog_t *prog, int slot)
{
	int i;
	for (i = 0; i < prog->numfielddefs; i++)
	{
		int o = prog->fielddefs[i].ofs;
		if ((prog->fielddefs[i].type & ~DEF_SAVEGLOBAL) == ev_vector && slot >= o && slot <= o + 2)
			return false;
	}
	return slot > 0 && slot < prog->entityfields;
}

void PRVM_FieldOrder_Apply(prvm_prog_t *prog)
{
	int t_think, t_nextthink, t_predraw, t_drawmask;
	int think, nextthink, predraw, drawmask, block, i, k, nswap = 0;
	int from[2], to[2], *map;
	unsigned char *isfieldglobal;

	prog->fieldorder_inv = NULL;
	prog->fieldorder_isref = NULL;
	if (!prvm_fieldorder.integer || prog != CLVM_prog)
		return;

	think = FieldOrder_Find(prog, "think", &t_think);
	nextthink = FieldOrder_Find(prog, "nextthink", &t_nextthink);
	predraw = FieldOrder_Find(prog, "predraw", &t_predraw);
	drawmask = FieldOrder_Find(prog, "drawmask", &t_drawmask);
	if (think < 0 || nextthink < 0 || predraw < 0 || drawmask < 0)
		return;
	if (t_think == ev_vector || t_nextthink == ev_vector || t_predraw == ev_vector || t_drawmask == ev_vector)
		return;
	// the 4-slot (16 byte) block holding drawmask must also hold predraw
	block = drawmask & ~3;
	if ((predraw & ~3) != block)
		return;
	// fields to move in (think, nextthink when outside the block), slots to give up (other single fields)
	for (i = 0, k = 0; i < 2; i++)
	{
		int f = i ? nextthink : think;
		if ((f & ~3) != block)
		{
			if (!FieldOrder_Single(prog, f))
				return;
			from[nswap++] = f;
		}
	}
	for (i = block; i < block + 4 && k < nswap; i++)
		if (i != drawmask && i != predraw && i != think && i != nextthink && FieldOrder_Single(prog, i))
			to[k++] = i;
	if (k < nswap)
		return; // no room
	if (!nswap)
		return; // already together

	map = (int *)Mem_Alloc(prog->progs_mempool, prog->entityfields * sizeof(int));
	for (i = 0; i < prog->entityfields; i++)
		map[i] = i;
	for (i = 0; i < nswap; i++)
	{
		map[from[i]] = to[i];
		map[to[i]] = from[i];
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
	// refuse when an untyped constant holds a slot number involved: it might be a field reference we can't see
	{
		unsigned char *typed = (unsigned char *)Mem_Alloc(tempmempool, prog->numglobals);
		qbool ambiguous = false;
		for (i = 0; i < prog->numglobaldefs; i++)
			if (prog->globaldefs[i].ofs >= 0 && prog->globaldefs[i].ofs < prog->numglobals)
				typed[prog->globaldefs[i].ofs] = 1;
		for (i = 0; i < prog->numglobals && !ambiguous; i++)
		{
			int v = prog->globals.ip[i];
			if (isfieldglobal[i] || typed[i] || v <= 0 || v >= prog->entityfields || map[v] == v)
				continue;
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
		if (isfieldglobal[i] && prog->globals.ip[i] > 0 && prog->globals.ip[i] < prog->entityfields)
			prog->globals.ip[i] = map[prog->globals.ip[i]];
	for (i = 0; i < prog->numfielddefs; i++)
		if (prog->fielddefs[i].ofs < (unsigned int)prog->entityfields)
			prog->fielddefs[i].ofs = map[prog->fielddefs[i].ofs];

	// the swap is its own inverse; kept for prvm_statehash, which hashes the upstream layout
	prog->fieldorder_inv = map;
	prog->fieldorder_isref = isfieldglobal;
	Con_DPrintf("%s: grouped think/nextthink/predraw/drawmask in entity slots %d-%d\n", prog->name, block, block + 3);
}

void PRVM_FieldOrder_Free(prvm_prog_t *prog)
{
	// both live in progs_mempool, freed with it
	prog->fieldorder_inv = NULL;
	prog->fieldorder_isref = NULL;
}
