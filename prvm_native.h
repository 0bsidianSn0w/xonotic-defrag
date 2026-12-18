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
prvm_native: runs QuakeC as native code (xonotic-rs).

When a progs is loaded, the Rust library qcjit (crates/qcjit in xonotic-rs) compiles every QuakeC function to
machine code, or loads it from <userdir>/qcache if this exact progs was compiled before. PRVM_ExecuteProgram then
calls that code instead of interpreting. Results are bit-identical to the interpreter, which remains in use when:
- the engine is built without qcjit (XRS_QC not defined),
- prvm_native is 0 when the progs is loaded, or compiling failed,
- a debugging feature is on: prvm_traceqc, watchpoints, breakpoints, prvm_statementprofiling, prvm_coverage,
  prvm_timeprofiling. prvm_profile only counts interpreted code.
*/

#ifndef PRVM_NATIVE_H
#define PRVM_NATIVE_H

#include "qtypes.h"

struct prvm_prog_s;

void PRVM_Native_Init(void);
/// compile or load native code for a progs that has just been loaded
void PRVM_Native_Load(struct prvm_prog_s *prog);
/// free it again (before the progs mempool goes)
void PRVM_Native_Free(struct prvm_prog_s *prog);
/// run function fnum natively; returns false if the interpreter has to do it
// debugging: when set, the client VM also sees no wall clock (cltime and gettime() follow cl.time), so runs
// of the same demo are deterministic and can be compared frame by frame
extern struct cvar_s prvm_statehash;
// number of frames hashed so far (frame numbers of the statehash lines)
extern int prvm_statehash_frames;
// debugging: prints a hash of the VM's globals and entity fields when prvm_statehash is set
void PRVM_Native_StateHash(struct prvm_prog_s *prog, const char *where);
qbool PRVM_Native_Execute(struct prvm_prog_s *prog, int fnum, const char *errormessage, const char *vmname);

#endif
