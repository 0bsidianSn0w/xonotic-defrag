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

#ifndef PRVM_FIELDORDER_H
#define PRVM_FIELDORDER_H
// xonotic-rs: groups the entity fields the engine reads every frame in one cache line (prvm_fieldorder.c)
struct prvm_prog_s;
void PRVM_FieldOrder_Init(void);
/// call during program load, after statements and globals are in place and before field offsets are looked up
void PRVM_FieldOrder_Apply(struct prvm_prog_s *prog);
void PRVM_FieldOrder_Free(struct prvm_prog_s *prog);
#endif
