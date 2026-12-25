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

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/

// xonotic-rs: the builtins that draw, which the client's and the menu's QuakeC share, are crates/xrs/src/clvm2/draw.rs.
// Included by prvm_cmds.h, only for XRS_RUST.

#ifndef XRS_VMDRAW_H
#define XRS_VMDRAW_H

void xrs_clvm2_precache_pic(struct prvm_prog_s *prog);
#define VM_precache_pic xrs_clvm2_precache_pic
void xrs_clvm2_getimagesize(struct prvm_prog_s *prog);
#define VM_getimagesize xrs_clvm2_getimagesize
void xrs_clvm2_drawcharacter(struct prvm_prog_s *prog);
#define VM_drawcharacter xrs_clvm2_drawcharacter
void xrs_clvm2_drawstring(struct prvm_prog_s *prog);
#define VM_drawstring xrs_clvm2_drawstring
void xrs_clvm2_drawcolorcodedstring(struct prvm_prog_s *prog);
#define VM_drawcolorcodedstring xrs_clvm2_drawcolorcodedstring
void xrs_clvm2_stringwidth(struct prvm_prog_s *prog);
#define VM_stringwidth xrs_clvm2_stringwidth
void xrs_clvm2_findfont(struct prvm_prog_s *prog);
#define VM_findfont xrs_clvm2_findfont
void xrs_clvm2_loadfont(struct prvm_prog_s *prog);
#define VM_loadfont xrs_clvm2_loadfont
void xrs_clvm2_drawpic(struct prvm_prog_s *prog);
#define VM_drawpic xrs_clvm2_drawpic
void xrs_clvm2_drawrotpic(struct prvm_prog_s *prog);
#define VM_drawrotpic xrs_clvm2_drawrotpic
void xrs_clvm2_drawsubpic(struct prvm_prog_s *prog);
#define VM_drawsubpic xrs_clvm2_drawsubpic
void xrs_clvm2_drawfill(struct prvm_prog_s *prog);
#define VM_drawfill xrs_clvm2_drawfill
void xrs_clvm2_drawsetcliparea(struct prvm_prog_s *prog);
#define VM_drawsetcliparea xrs_clvm2_drawsetcliparea

#endif
