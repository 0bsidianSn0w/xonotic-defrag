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

// xonotic-rs: builtins of the server's QuakeC that do real work are crates/xrs/src/svvm. This is the C side of it. Only
// for XRS_RUST, for svvm_cmds.c.

#ifndef XRS_SVVM_H
#define XRS_SVVM_H

// Server in svvm/vm.rs, defined in svvm_cmds.c
typedef struct xrs_svvm_env_s
{
	model_t *const *models;
	const double *time;
	const void *customstats;
	const int *customstats_last;

	const cvar_t *blowupfallenzombies;
	const cvar_t *findradiusdistancetobox;
	const cvar_t *supporttagscale;
	const cvar_t *viewmodel_scale;

	int (*entities_in_box)(const float *mins, const float *maxs, int maxlist, prvm_edict_t **list);
	int (*pitchsign)(prvm_prog_t *prog, prvm_edict_t *ent);
}
xrs_svvm_env_t;

extern const xrs_svvm_env_t xrs_svvm_env;

void xrs_svvm_updatecustomstats(prvm_prog_t *prog, prvm_edict_t *ent, int *stats);
void xrs_svvm_entitymatrix(prvm_prog_t *prog, prvm_edict_t *ent, matrix4x4_t *out, qbool viewmatrix);

// the builtins: the table in svvm_cmds.c points straight at them
void xrs_svvm_findradius(prvm_prog_t *prog);
#define VM_SV_findradius xrs_svvm_findradius
void xrs_svvm_findbox(prvm_prog_t *prog);
#define VM_SV_findbox xrs_svvm_findbox
void xrs_svvm_gettaginfo(prvm_prog_t *prog);
#define VM_SV_gettaginfo xrs_svvm_gettaginfo
void xrs_svvm_skel_build(prvm_prog_t *prog);
#define VM_SV_skel_build xrs_svvm_skel_build
void xrs_svvm_frameforname(prvm_prog_t *prog);
#define VM_SV_frameforname xrs_svvm_frameforname
void xrs_clvm_skel_get_bonerel(prvm_prog_t *prog);
#define VM_SV_skel_get_bonerel xrs_clvm_skel_get_bonerel
void xrs_clvm_skel_get_boneabs(prvm_prog_t *prog);
#define VM_SV_skel_get_boneabs xrs_clvm_skel_get_boneabs
void xrs_clvm_skel_set_bone(prvm_prog_t *prog);
#define VM_SV_skel_set_bone xrs_clvm_skel_set_bone
void xrs_clvm_skel_mul_bone(prvm_prog_t *prog);
#define VM_SV_skel_mul_bone xrs_clvm_skel_mul_bone
void xrs_clvm_skel_mul_bones(prvm_prog_t *prog);
#define VM_SV_skel_mul_bones xrs_clvm_skel_mul_bones

_Static_assert(sizeof(xrs_svvm_env_t) == 10 * sizeof(void *), "layout crates/xrs/src/svvm relies on (Server)");
_Static_assert(MIN_VM_STAT == 32 && MAX_CL_STATS == 256 && MAX_MODELS == 8192 && MAX_EDICTS == 32768 && mod_alias == 3, "constants of crates/xrs/src/svvm");

#endif
