#ifndef PRVM_FIELDORDER_H
#define PRVM_FIELDORDER_H
// xonotic-rs: groups the entity fields the engine reads every frame in one cache line (prvm_fieldorder.c)
struct prvm_prog_s;
void PRVM_FieldOrder_Init(void);
/// call during program load, after statements and globals are in place and before field offsets are looked up
void PRVM_FieldOrder_Apply(struct prvm_prog_s *prog);
void PRVM_FieldOrder_Free(struct prvm_prog_s *prog);
#endif
