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
qbool PRVM_Native_Execute(struct prvm_prog_s *prog, int fnum, const char *errormessage, const char *vmname);

#endif
