/*
Copyright (C) 1996-1997 Id Software, Inc.
Copyright (C) 2002-2026 DarkPlaces contributors (CREDITS.md and the git history)
Copyright (C) 2026 xonotic-rs contributors

Reproduces the QuakeC interpreter of prvm_exec.c and prvm_execprogram.h,
whose copyright carries over.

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
prvm_native: glue between the QuakeC VM and native code from qcjit. See prvm_native.h.

The helpers below are called from generated code for everything that is rare or needs engine functions
(errors, warnings, builtins, strings). Each one reproduces the interpreter (prvm_execprogram.h) exactly,
including its messages, so nothing observable changes.
*/

#include "quakedef.h"
#include "progsvm.h"
#include "prvm_native.h"
#include <stddef.h>
#include <stdint.h>

cvar_t prvm_native = {CF_CLIENT | CF_SERVER, "prvm_native", "1", "run QuakeC as native code compiled when a progs is loaded (bit-identical to the interpreter); 0 = interpreter. Applies to progs loaded afterwards"};
cvar_t prvm_statehash = {CF_CLIENT, "prvm_statehash", "0", "debugging (xonotic-rs): print a hash of the client VM's globals and entities after every CSQC_UpdateView, to compare runs (tools/compare.sh); N >= 2 also dumps the raw state of frame N to statedump-N.bin (tools/statediff.py)"};
cvar_t prvm_native_cache = {CF_CLIENT | CF_SERVER, "prvm_native_cache", "1", "keep compiled QuakeC in <userdir>/qcache so each progs is only compiled once"};

extern cvar_t prvm_traceqc, prvm_statementprofiling, prvm_timeprofiling, prvm_coverage, prvm_garbagecollection_enable, prvm_gameplayfix_div0is0;
extern qbool prvm_runawaycheck;

// ---- ABI shared with crates/qcjit/src/abi.rs (keep in sync, ABI_VERSION) ---------------------------------------

#define XRS_QC_ABI_VERSION 1

typedef struct xrs_qc_layout_s
{
	uint32_t abi_version;
	int32_t prog_depth, prog_stack, prog_localstack, prog_localstack_used, prog_xfunction, prog_xstatement, prog_argc,
		prog_functions, prog_edicts, prog_max_edicts, prog_edictsfields, prog_entityfieldsarea, prog_allowworldwrites;
	int32_t stack_size, stack_s, stack_f;
	int32_t edict_size, edict_fields;
	int32_t function_size;
	int32_t max_stack_depth, localstack_size;
} xrs_qc_layout_t;

typedef struct xrs_qc_func_s
{
	int32_t first_statement, parm_start, locals, numparms;
	uint8_t parm_size[8];
} xrs_qc_func_t;

typedef struct xrs_qc_input_s
{
	const mstatement_t *statements;
	int32_t numstatements;
	const xrs_qc_func_t *funcs;
	int32_t numfunctions;
	int32_t numglobals;
	int32_t entityfields;
	const char *cache_dir;
	int32_t threads;
} xrs_qc_input_t;

struct xrs_qcctx_s;
typedef void (*xrs_qcfn_t)(struct xrs_qcctx_s *c);

typedef struct xrs_qcctx_s
{
	// read by generated code at fixed offsets
	prvm_prog_t *prog;
	prvm_int_t *globals;
	void **natives;
	int32_t jumpcount;
	int32_t pad;
	void (*h_error)(struct xrs_qcctx_s *c, int kind, int st);
	int (*h_warn)(struct xrs_qcctx_s *c, int kind, int st, int extra);
	void (*h_builtin)(struct xrs_qcctx_s *c, int fnum);
	int (*h_strcmp)(struct xrs_qcctx_s *c, int a, int b);
	int (*h_nots)(struct xrs_qcctx_s *c, int a);
	void (*h_gcstr)(struct xrs_qcctx_s *c, int a);
	void (*h_state)(struct xrs_qcctx_s *c, int st);
	void (*h_runaway)(struct xrs_qcctx_s *c, int st);
	const int *gc_enable;
	// C side only
	void *handle;
	prvm_builtin_t *builtinof; // per function: its builtin, NULL for QuakeC functions (dense, unlike prog->functions)
} xrs_qcctx_t;

#define XRS_STATIC_ASSERT(c, m) typedef char xrs_assert_##m[(c) ? 1 : -1]
XRS_STATIC_ASSERT(sizeof(mstatement_t) == 16, statement_size);
XRS_STATIC_ASSERT(offsetof(mstatement_t, operand) == 4, statement_operand);
XRS_STATIC_ASSERT(sizeof(prvm_int_t) == 4 && sizeof(prvm_vec_t) == 4, vm32);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, prog) == 0, ctx_prog);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, globals) == 8, ctx_globals);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, natives) == 16, ctx_natives);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, jumpcount) == 24, ctx_jumpcount);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_error) == 32, ctx_h_error);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_warn) == 40, ctx_h_warn);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_builtin) == 48, ctx_h_builtin);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_strcmp) == 56, ctx_h_strcmp);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_nots) == 64, ctx_h_nots);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_gcstr) == 72, ctx_h_gcstr);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_state) == 80, ctx_h_state);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, h_runaway) == 88, ctx_h_runaway);
XRS_STATIC_ASSERT(offsetof(xrs_qcctx_t, gc_enable) == 96, ctx_gc_enable);
XRS_STATIC_ASSERT(offsetof(xrs_qc_input_t, threads) == 48, input_layout);
XRS_STATIC_ASSERT(sizeof(((prvm_prog_t *)0)->allowworldwrites) == 1, allowworldwrites_byte);

#ifdef XRS_QC
void *xrs_qc_compile(const xrs_qc_layout_t *layout, const xrs_qc_input_t *input, void **natives_out, char *log, size_t loglen);
void xrs_qc_free(void *handle);
#else
static void *xrs_qc_compile(const xrs_qc_layout_t *layout, const xrs_qc_input_t *input, void **natives_out, char *log, size_t loglen)
{
	dp_strlcpy(log, "engine built without qcjit", loglen);
	return NULL;
}
static void xrs_qc_free(void *handle) {}
#endif

// ---- helpers called from generated code -----------------------------------------------------------------------

#define XOPA ((prvm_eval_t *)&prog->globals.fp[s->operand[0]])
#define XOPB ((prvm_eval_t *)&prog->globals.fp[s->operand[1]])
#define XOPC ((prvm_eval_t *)&prog->globals.fp[s->operand[2]])

static void XRS_Error(xrs_qcctx_t *c, int kind, int st)
{
	prvm_prog_t *prog = c->prog;
	const mstatement_t *s = &prog->statements[st >= 0 ? st : 0];
	if (st >= 0)
		prog->xstatement = st;
	switch (kind)
	{
	case 1: prog->error_cmd("NULL function in %s", prog->name); break;
	case 2: prog->error_cmd("%s attempted CALL outside the program", prog->name); break;
	case 3: prog->error_cmd("stack overflow"); break;
	case 4: prog->error_cmd("PRVM_ExecuteProgram: locals stack overflow in %s", prog->name); break;
	case 5: prog->error_cmd("%s attempted to write to an out of bounds address %"PRVM_PRIu"+%"PRVM_PRIi"", prog->name, XOPB->_uint, XOPC->_int); break;
	case 6: prog->error_cmd("%s attempted to address an out of bounds edict number", prog->name); break;
	case 7: prog->error_cmd("%s attempted to address an invalid field (%"PRVM_PRIu") in an edict", prog->name, XOPB->_uint); break;
	case 8: prog->error_cmd("%s attempted to read an out of bounds edict number", prog->name); break;
	case 9: prog->error_cmd("%s attempted to read an invalid field in an edict (%"PRVM_PRIu")", prog->name, XOPB->_uint); break;
	case 10: prog->error_cmd("%s attempted to write to an invalid indexed global", prog->name); break;
	case 11: prog->error_cmd("%s attempted to read an invalid indexed global", prog->name); break;
	case 12: prog->error_cmd("Progs boundcheck failed in %s, value is < %"PRVM_PRIi" or >= %"PRVM_PRIi"", prog->name, XOPC->_int, XOPB->_int); break;
	case 13: prog->error_cmd("%s attempted to read from an out of bounds address %u+%"PRVM_PRIi"", prog->name, (unsigned int)s->operand[0], XOPB->_int); break;
	case 14: prog->error_cmd("%s attempted to read from an out of bounds address %u+%"PRVM_PRIi"", prog->name, (unsigned int)XOPA->_int, XOPB->_int); break;
	}
	prog->error_cmd("%s: native code error %d", prog->name, kind);
}

static int XRS_Warn(xrs_qcctx_t *c, int kind, int st, int extra)
{
	prvm_prog_t *prog = c->prog;
	const mstatement_t *s = &prog->statements[st];
	prog->xstatement = st;
	switch (kind)
	{
	case 1: VM_Warning(prog, "Attempted division of %f by zero\n", XOPA->_float); break;
	case 2: VM_Warning(prog, "Attempted division of '%f %f %f' by zero\n", XOPA->vector[0], XOPA->vector[1], XOPA->vector[2]); break;
	case 3: VM_Warning(prog, "Attempted division of %"PRVM_PRIi" by %"PRVM_PRIi"\n", XOPA->_int, XOPB->_int); break;
	case 4: VM_Warning(prog, "Attempted division of %"PRVM_PRIi" by zero\n", XOPA->_int); break;
	case 5: VM_Warning(prog, "Attempted division of %f by zero\n", XOPA->_float); break;
	case 6: VM_Warning(prog, "Attempted division of %"PRVM_PRIu" by zero\n", XOPA->_uint); break;
	case 7: VM_Warning(prog, "Attempted assignment to world.%s (edictnum 0 field %"PRVM_PRIi"+%"PRVM_PRIi")\n", PRVM_GetString(prog, PRVM_ED_FieldAtOfs(prog, (unsigned int)extra)->s_name), XOPB->_int, XOPC->_int); break;
	}
	return prvm_gameplayfix_div0is0.integer;
}

static void XRS_Builtin(xrs_qcctx_t *c, int fnum)
{
	prvm_prog_t *prog = c->prog;
	mfunction_t *f;
	prvm_builtin_t b = c->builtinof[fnum];
	if (b)
	{
		prog->xfunction->builtinsprofile++;
		b(prog);
		return;
	}
	f = &prog->functions[fnum];
	if (f->first_statement < 0)
	{
		int builtinnumber = -f->first_statement;
		prog->xfunction->builtinsprofile++;
		if (builtinnumber < prog->numbuiltins && prog->builtins[builtinnumber])
		{
			prog->builtins[builtinnumber](prog);
			return;
		}
		prog->error_cmd("No such builtin #%i in %s. This program is corrupt or incompatible with DarkPlaces (or this version of it)", builtinnumber, prog->name);
	}
	prog->error_cmd("%s: function %i has no native code", prog->name, fnum);
}

static int XRS_Strcmp(xrs_qcctx_t *c, int a, int b)
{
	return strcmp(PRVM_GetString(c->prog, a), PRVM_GetString(c->prog, b));
}

static int XRS_NotS(xrs_qcctx_t *c, int a)
{
	return !a || !*PRVM_GetString(c->prog, a);
}

static void XRS_GCStr(xrs_qcctx_t *c, int a)
{
	PRVM_GetString(c->prog, a);
}

static void XRS_State(xrs_qcctx_t *c, int st)
{
	prvm_prog_t *prog = c->prog;
	const mstatement_t *s = &prog->statements[st];
	if (prog->flag & PRVM_OP_STATE)
	{
		prvm_edict_t *ed = PRVM_PROG_TO_EDICT(PRVM_gameglobaledict(self));
		PRVM_gameedictfloat(ed,nextthink) = PRVM_gameglobalfloat(time) + 0.1;
		PRVM_gameedictfloat(ed,frame) = XOPA->_float;
		PRVM_gameedictfunction(ed,think) = XOPB->function;
	}
	else
	{
		prog->xstatement = st;
		prog->error_cmd("OP_STATE not supported by %s", prog->name);
	}
}

static void XRS_Runaway(xrs_qcctx_t *c, int st)
{
	prvm_prog_t *prog = c->prog;
	if (prvm_runawaycheck)
	{
		prog->xstatement = st;
		PRVM_Profile(prog, 1<<30, 0.01, 0);
		prog->error_cmd("%s runaway loop counter hit limit of %d jumps\ntip: read above for list of most-executed functions", prog->name, c->jumpcount);
	}
}

// ---- engine side ------------------------------------------------------------------------------------------------

void PRVM_Native_Init(void)
{
	Cvar_RegisterVariable(&prvm_native);
	Cvar_RegisterVariable(&prvm_native_cache);
	Cvar_RegisterVariable(&prvm_statehash);
}

void PRVM_Native_Load(prvm_prog_t *prog)
{
	xrs_qc_layout_t layout;
	xrs_qc_input_t in;
	xrs_qc_func_t *funcs;
	xrs_qcctx_t *c;
	char log[256], cachedir[MAX_OSPATH];
	void *handle;
	int i, j;

	prog->native = NULL;
	if (!prvm_native.integer)
		return;

	memset(&layout, 0, sizeof(layout));
	layout.abi_version = XRS_QC_ABI_VERSION;
	layout.prog_depth = offsetof(prvm_prog_t, depth);
	layout.prog_stack = offsetof(prvm_prog_t, stack);
	layout.prog_localstack = offsetof(prvm_prog_t, localstack);
	layout.prog_localstack_used = offsetof(prvm_prog_t, localstack_used);
	layout.prog_xfunction = offsetof(prvm_prog_t, xfunction);
	layout.prog_xstatement = offsetof(prvm_prog_t, xstatement);
	layout.prog_argc = offsetof(prvm_prog_t, argc);
	layout.prog_functions = offsetof(prvm_prog_t, functions);
	layout.prog_edicts = offsetof(prvm_prog_t, edicts);
	layout.prog_max_edicts = offsetof(prvm_prog_t, max_edicts);
	layout.prog_edictsfields = offsetof(prvm_prog_t, edictsfields);
	layout.prog_entityfieldsarea = offsetof(prvm_prog_t, entityfieldsarea);
	layout.prog_allowworldwrites = offsetof(prvm_prog_t, allowworldwrites);
	layout.stack_size = sizeof(prvm_stack_t);
	layout.stack_s = offsetof(prvm_stack_t, s);
	layout.stack_f = offsetof(prvm_stack_t, f);
	layout.edict_size = sizeof(prvm_edict_t);
	layout.edict_fields = offsetof(prvm_edict_t, fields);
	layout.function_size = sizeof(mfunction_t);
	layout.max_stack_depth = PRVM_MAX_STACK_DEPTH;
	layout.localstack_size = PRVM_LOCALSTACK_SIZE;

	funcs = (xrs_qc_func_t *)Mem_Alloc(prog->progs_mempool, prog->numfunctions * sizeof(*funcs));
	for (i = 0; i < prog->numfunctions; i++)
	{
		mfunction_t *f = &prog->functions[i];
		funcs[i].first_statement = f->first_statement;
		funcs[i].parm_start = f->parm_start;
		funcs[i].locals = f->locals;
		funcs[i].numparms = f->numparms;
		for (j = 0; j < 8; j++)
			funcs[i].parm_size[j] = j < MAX_PARMS ? f->parm_size[j] : 0;
	}

	c = (xrs_qcctx_t *)Mem_Alloc(prog->progs_mempool, sizeof(*c));
	c->natives = (void **)Mem_Alloc(prog->progs_mempool, prog->numfunctions * sizeof(void *));

	memset(&in, 0, sizeof(in));
	in.statements = prog->statements;
	in.numstatements = prog->numstatements;
	in.funcs = funcs;
	in.numfunctions = prog->numfunctions;
	in.numglobals = prog->numglobals;
	in.entityfields = prog->entityfields;
	in.cache_dir = NULL;
	if (prvm_native_cache.integer && fs_userdir[0])
	{
		dpsnprintf(cachedir, sizeof(cachedir), "%sqcache", fs_userdir);
		in.cache_dir = cachedir;
	}

	log[0] = 0;
	handle = xrs_qc_compile(&layout, &in, c->natives, log, sizeof(log));
	Mem_Free(funcs);
	if (!handle)
	{
		Con_DPrintf("%s: QuakeC stays interpreted (%s)\n", prog->name, log);
		Mem_Free(c->natives);
		Mem_Free(c);
		return;
	}
	Con_DPrintf("%s: native QuakeC: %s\n", prog->name, log);

	c->prog = prog;
	c->globals = prog->globals.ip;
	c->h_error = XRS_Error;
	c->h_warn = XRS_Warn;
	c->h_builtin = XRS_Builtin;
	c->h_strcmp = XRS_Strcmp;
	c->h_nots = XRS_NotS;
	c->h_gcstr = XRS_GCStr;
	c->h_state = XRS_State;
	c->h_runaway = XRS_Runaway;
	c->gc_enable = &prvm_garbagecollection_enable.integer;
	c->handle = handle;
	// the builtin of each function, looked up once (XRS_Builtin runs for every builtin call)
	c->builtinof = (prvm_builtin_t *)Mem_Alloc(prog->progs_mempool, prog->numfunctions * sizeof(prvm_builtin_t));
	for (i = 0; i < prog->numfunctions; i++)
	{
		int n = -prog->functions[i].first_statement;
		if (n > 0 && n < prog->numbuiltins)
			c->builtinof[i] = prog->builtins[n];
	}
	prog->native = c;
}

void PRVM_Native_Free(prvm_prog_t *prog)
{
	xrs_qcctx_t *c = (xrs_qcctx_t *)prog->native;
	if (!c)
		return;
	prog->native = NULL;
	xrs_qc_free(c->handle);
	// c and c->natives live in the progs mempool
}

qbool PRVM_Native_Execute(prvm_prog_t *prog, int fnum, const char *errormessage, const char *vmname)
{
	xrs_qcctx_t *c = (xrs_qcctx_t *)prog->native;
	mfunction_t *func;
	int restorevm_tempstringsbuf_cursize, savedjumps;
	double calltime, tm;

	if (!c || !prvm_native.integer)
		return false;
	// debugging features need the interpreter
	if (prvm_traceqc.integer || prvm_statementprofiling.integer || prvm_timeprofiling.integer || prvm_coverage.integer
	 || prog->watch_global_type != ev_void || prog->watch_field_type != ev_void || prog->break_statement >= 0)
		return false;
	// bad function numbers: let the interpreter report them
	if (fnum <= 0 || fnum >= prog->numfunctions || !c->natives[fnum])
		return false;

	calltime = Sys_DirtyTime();
	func = &prog->functions[fnum];
	// after executing this function, delete all tempstrings it created
	restorevm_tempstringsbuf_cursize = prog->tempstringsbuf.cursize;
	prog->trace = 0;
	savedjumps = c->jumpcount;
	c->jumpcount = 0;

	((xrs_qcfn_t)c->natives[fnum])(c);

	c->jumpcount = savedjumps;
	if (developer_insane.integer && prog->tempstringsbuf.cursize > restorevm_tempstringsbuf_cursize)
		Con_DPrintf("%s_ExecuteProgram: %s used %i bytes of tempstrings\n", vmname, PRVM_GetString(prog, prog->functions[fnum].s_name), prog->tempstringsbuf.cursize - restorevm_tempstringsbuf_cursize);
	prog->tempstringsbuf.cursize = restorevm_tempstringsbuf_cursize;

	tm = Sys_DirtyTime() - calltime;if (tm < 0 || tm >= 1800) tm = 0;
	func->totaltime += tm;

	if (prog == SVVM_prog)
		SV_FlushBroadcastMessages();
	return true;
}

static uint64_t StateHash_Bytes(uint64_t h, const void *data, size_t len)
{
	const unsigned char *p = (const unsigned char *)data;
	size_t i;
	for (i = 0; i < len; i++)
		h = (h ^ p[i]) * 0x100000001b3ULL;
	return h;
}

int prvm_statehash_frames;

/// state in the upstream field layout (undoes prvm_fieldorder.c), so runs with and without it compare equal
static const int *StateHash_Globals(prvm_prog_t *prog, int *buf)
{
	int i;
	if (!prog->fieldorder_inv)
		return prog->globals.ip;
	for (i = 0; i < prog->numglobals; i++)
	{
		int v = prog->globals.ip[i];
		buf[i] = (prog->fieldorder_isref[i] && v > 0 && v < prog->entityfields) ? prog->fieldorder_inv[v] : v;
	}
	return buf;
}

static const int *StateHash_Fields(prvm_prog_t *prog, const int *fields, int *buf)
{
	int j;
	if (!prog->fieldorder_inv)
		return fields;
	for (j = 0; j < prog->entityfields; j++)
		buf[j] = fields[prog->fieldorder_map[j]];
	return buf;
}

void PRVM_Native_StateHash(prvm_prog_t *prog, const char *where)
{
	static int *gbuf, *fbuf;
	static int gbufsize, fbufsize;
	int frame = prvm_statehash_frames;
	char vabuf[64];
	uint64_t h = 0xcbf29ce484222325ULL;
	int i;
	if (!prvm_statehash.integer || !prog->loaded)
		return;
	if (gbufsize < prog->numglobals)
	{
		gbuf = (int *)Mem_Realloc(tempmempool, gbuf, prog->numglobals * sizeof(int));
		gbufsize = prog->numglobals;
	}
	if (fbufsize < prog->entityfields)
	{
		fbuf = (int *)Mem_Realloc(tempmempool, fbuf, prog->entityfields * sizeof(int));
		fbufsize = prog->entityfields;
	}
	h = StateHash_Bytes(h, StateHash_Globals(prog, gbuf), prog->numglobals * sizeof(int));
	h = StateHash_Bytes(h, &prog->num_edicts, sizeof(prog->num_edicts));
	for (i = 0; i < prog->num_edicts; i++)
	{
		prvm_edict_t *ed = PRVM_EDICT_NUM(i);
		unsigned char isfree = ed->free;
		h = StateHash_Bytes(h, &isfree, 1);
		if (!isfree)
			h = StateHash_Bytes(h, StateHash_Fields(prog, ed->fields.ip, fbuf), prog->entityfields * sizeof(int));
	}
	if (prvm_statehash.integer >= 2 && frame == prvm_statehash.integer)
	{
		// raw dump for finding what differs: globals, then each edict's free flag and fields
		qfile_t *f = FS_OpenRealFile(va(vabuf, sizeof(vabuf), "statedump-%d.bin", frame), "wb", false);
		if (f)
		{
			FS_Write(f, &prog->numglobals, sizeof(int));
			FS_Write(f, &prog->entityfields, sizeof(int));
			FS_Write(f, &prog->num_edicts, sizeof(int));
			FS_Write(f, StateHash_Globals(prog, gbuf), prog->numglobals * sizeof(int));
			for (i = 0; i < prog->num_edicts; i++)
			{
				prvm_edict_t *ed = PRVM_EDICT_NUM(i);
				int isfree = ed->free;
				FS_Write(f, &isfree, sizeof(int));
				FS_Write(f, StateHash_Fields(prog, ed->fields.ip, fbuf), prog->entityfields * sizeof(int));
			}
			FS_Close(f);
		}
	}
	Con_Printf("statehash %s %d %016llx\n", where, frame, (unsigned long long)h);
	prvm_statehash_frames = frame + 1;
}
