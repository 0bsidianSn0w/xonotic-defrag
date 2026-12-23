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

// xonotic-rs: builtins of the client's QuakeC and what the engine does around its calls are crates/xrs/src/clvm.
// This is the C side of it: what the Rust exports, and what it uses of the engine. Only for XRS_RUST.

#ifndef XRS_CLVM_H
#define XRS_CLVM_H

#include "quakedef.h"
#include "csprogs.h"

struct vmparticlespawner_s;
struct vmparticletheme_s;

// Env in clvm/vm.rs, defined in clvm_cmds.c
typedef struct xrs_clvm_env_s
{
	client_state_t *client;
	prvm_prog_t *prog;
	const protocolversion_t *protocol;
	const unsigned int *servermovesequence;
	sizebuf_t *message;
	const double *realtime;

	int *numentities;
	const int *maxentities;
	entity_render_t *const *const *entities;
	const matrix4x4_t *viewmatrix;
	int *viewrect; // x, y, z, width, height, depth
	float *frustum; // x, y
	float *ortho; // x, y
	int *useperspective;
	qbool *isoverlay;
	const qbool *ismain;
	float *quality;
	float *fog; // density, red, green, blue, alpha, start, end, height, fadedepth
	const int *vidwidth;
	const unsigned char (*pantscolormap)[3];
	const unsigned char (*shirtcolormap)[3];
	struct vmparticlespawner_s *spawner;

	const cvar_t *vid_conwidth;
	const cvar_t *vid_conheight;
	const cvar_t *v_flipped;
	const cvar_t *r_drawworld;
	const cvar_t *r_fullbright;
	const cvar_t *r_lerpsprites;
	const cvar_t *r_lerpmodels;
	const cvar_t *developer_extra;
	const cvar_t *csqc_lowres;
	const cvar_t *nocullface;
	const cvar_t *cl_noplayershadow;
	const cvar_t *blowupfallenzombies;
	const cvar_t *findradiusdistancetobox;
	const cvar_t *supporttagscale;
	const cvar_t *statehash;

	const char *(*get_string)(prvm_prog_t *prog, int num);
	int (*set_tempstring)(prvm_prog_t *prog, const char *s, size_t slen);
	void (*warning)(prvm_prog_t *prog, const char *fmt, ...);
	void (*dprintf)(const char *fmt, ...);
	size_t (*strlcpy_warn)(char *dst, const char *src, size_t dsize, const char *func, unsigned line);
	unsigned int (*edict_error)(prvm_prog_t *prog, unsigned int n, const char *filename, int fileline);
	void (*host_error)(const char *error, ...);
	prvm_edict_t *(*edict_alloc)(prvm_prog_t *prog);
	void *(*mem_realloc)(void *pool, void *data, size_t size);
	double (*dirtytime)(void);
	int (*read_short)(sizebuf_t *sb);
	void (*relink)(int drawmask);
	entity_render_t *(*new_temp_entity)(double shadertime);
	void (*update_render_entity)(entity_render_t *ent);
	void (*frameblend)(frameblend_t *frameblend, const framegroupblend_t *framegroupblend, const model_t *model, double curtime);
	void (*update_skeleton)(prvm_prog_t *prog, prvm_edict_t *ed, const model_t *edmodel, const frameblend_t *frameblend);
	int (*tagindex)(const model_t *model, unsigned int skin, const char *tagname);
	int (*entities_in_box)(const float *mins, const float *maxs, int maxlist, prvm_edict_t **list);
	void (*recalc_draw)(void);
	void (*recalc_view)(void);
	int (*invert_full)(matrix4x4_t *out, const matrix4x4_t *in1);
	model_t *(*mesh_ui)(void);
	model_t *(*mesh_scene)(void);
	msurface_t *(*mesh_surface)(model_t *mod, const char *name, int drawflags, int materialflags);
	void (*spawner_init)(prvm_prog_t *prog, int maxthemes);
	qbool (*new_particle)(const struct vmparticletheme_s *theme, const float *org, const float *dir, const float *delay);
}
xrs_clvm_env_t;

extern const xrs_clvm_env_t xrs_clvm_env;

int xrs_clvm_tagmatrix(prvm_prog_t *prog, matrix4x4_t *out, prvm_edict_t *ent, int tagindex, prvm_vec_t *returnshadingorigin);
void xrs_clvm_entitymatrix(prvm_prog_t *prog, prvm_edict_t *ent, matrix4x4_t *out, qbool viewmatrix);
int xrs_clvm_pitchsign(prvm_edict_t *ent);
void xrs_csqc_readentities(void);
void xrs_csqc_setglobals(double frametime);

// the builtins: the table in clvm_cmds.c points straight at them
void xrs_clvm_addentities(prvm_prog_t *prog);
#define VM_CL_R_AddEntities xrs_clvm_addentities
void xrs_clvm_addentity(prvm_prog_t *prog);
#define VM_CL_R_AddEntity xrs_clvm_addentity
void xrs_clvm_setview(prvm_prog_t *prog);
#define VM_CL_R_SetView xrs_clvm_setview
void xrs_clvm_unproject(prvm_prog_t *prog);
#define VM_CL_unproject xrs_clvm_unproject
void xrs_clvm_project(prvm_prog_t *prog);
#define VM_CL_project xrs_clvm_project
void xrs_clvm_polygonbegin(prvm_prog_t *prog);
#define VM_CL_R_PolygonBegin xrs_clvm_polygonbegin
void xrs_clvm_polygonvertex(prvm_prog_t *prog);
#define VM_CL_R_PolygonVertex xrs_clvm_polygonvertex
void xrs_clvm_polygonend(prvm_prog_t *prog);
#define VM_CL_R_PolygonEnd xrs_clvm_polygonend
void xrs_clvm_findradius(prvm_prog_t *prog);
#define VM_CL_findradius xrs_clvm_findradius
void xrs_clvm_findbox(prvm_prog_t *prog);
#define VM_CL_findbox xrs_clvm_findbox
void xrs_clvm_getstatf(prvm_prog_t *prog);
#define VM_CL_getstatf xrs_clvm_getstatf
void xrs_clvm_getstati(prvm_prog_t *prog);
#define VM_CL_getstati xrs_clvm_getstati
void xrs_clvm_getstats(prvm_prog_t *prog);
#define VM_CL_getstats xrs_clvm_getstats
void xrs_clvm_getinputstate(prvm_prog_t *prog);
#define VM_CL_getinputstate xrs_clvm_getinputstate
void xrs_clvm_getentity(prvm_prog_t *prog);
#define VM_CL_GetEntity xrs_clvm_getentity
void xrs_clvm_setattachment(prvm_prog_t *prog);
#define VM_CL_setattachment xrs_clvm_setattachment
void xrs_clvm_gettagindex(prvm_prog_t *prog);
#define VM_CL_gettagindex xrs_clvm_gettagindex
void xrs_clvm_gettaginfo(prvm_prog_t *prog);
#define VM_CL_gettaginfo xrs_clvm_gettaginfo
void xrs_clvm_initparticlespawner(prvm_prog_t *prog);
#define VM_CL_InitParticleSpawner xrs_clvm_initparticlespawner
void xrs_clvm_resetparticle(prvm_prog_t *prog);
#define VM_CL_ResetParticle xrs_clvm_resetparticle
void xrs_clvm_particletheme(prvm_prog_t *prog);
#define VM_CL_ParticleTheme xrs_clvm_particletheme
void xrs_clvm_particlethemesave(prvm_prog_t *prog);
#define VM_CL_ParticleThemeSave xrs_clvm_particlethemesave
void xrs_clvm_particlethemefree(prvm_prog_t *prog);
#define VM_CL_ParticleThemeFree xrs_clvm_particlethemefree
void xrs_clvm_spawnparticle(prvm_prog_t *prog);
#define VM_CL_SpawnParticle xrs_clvm_spawnparticle
void xrs_clvm_delayedparticle(prvm_prog_t *prog);
#define VM_CL_SpawnParticleDelayed xrs_clvm_delayedparticle
void xrs_clvm_skel_build(prvm_prog_t *prog);
#define VM_CL_skel_build xrs_clvm_skel_build
void xrs_clvm_skel_get_numbones(prvm_prog_t *prog);
#define VM_CL_skel_get_numbones xrs_clvm_skel_get_numbones
void xrs_clvm_skel_get_bonename(prvm_prog_t *prog);
#define VM_CL_skel_get_bonename xrs_clvm_skel_get_bonename
void xrs_clvm_skel_get_boneparent(prvm_prog_t *prog);
#define VM_CL_skel_get_boneparent xrs_clvm_skel_get_boneparent
void xrs_clvm_skel_find_bone(prvm_prog_t *prog);
#define VM_CL_skel_find_bone xrs_clvm_skel_find_bone
void xrs_clvm_skel_get_bonerel(prvm_prog_t *prog);
#define VM_CL_skel_get_bonerel xrs_clvm_skel_get_bonerel
void xrs_clvm_skel_get_boneabs(prvm_prog_t *prog);
#define VM_CL_skel_get_boneabs xrs_clvm_skel_get_boneabs
void xrs_clvm_skel_set_bone(prvm_prog_t *prog);
#define VM_CL_skel_set_bone xrs_clvm_skel_set_bone
void xrs_clvm_skel_mul_bone(prvm_prog_t *prog);
#define VM_CL_skel_mul_bone xrs_clvm_skel_mul_bone
void xrs_clvm_skel_mul_bones(prvm_prog_t *prog);
#define VM_CL_skel_mul_bones xrs_clvm_skel_mul_bones
void xrs_clvm_skel_copybones(prvm_prog_t *prog);
#define VM_CL_skel_copybones xrs_clvm_skel_copybones
void xrs_clvm_frameforname(prvm_prog_t *prog);
#define VM_CL_frameforname xrs_clvm_frameforname
void xrs_clvm_frameduration(prvm_prog_t *prog);
#define VM_CL_frameduration xrs_clvm_frameduration
_Static_assert(sizeof(xrs_clvm_env_t) == 63 * sizeof(void *), "layout crates/xrs/src/clvm relies on (Env)");
_Static_assert(RENDER_VIEWMODEL == 4 && RENDER_EXTERIORMODEL == 8 && RENDER_WORLDOBJECT == 64 && RENDER_CUSTOMIZEDMODELLIGHT == 4096 && RENDER_SHADOW == 65536 && RENDER_LIGHT == 131072 && RENDER_NOSELFSHADOW == 262144
	&& RENDER_NODEPTHTEST == 1048576 && RENDER_ADDITIVE == 2097152 && RENDER_DOUBLESIDED == 4194304 && RENDER_DYNAMICMODELLIGHT == 8388608, "constants of crates/xrs/src/clvm/scene.rs");
_Static_assert(EF_ADDITIVE == 32 && EF_FULLBRIGHT == 512 && EF_NOSHADOW == 4096 && EF_NODEPTHTEST == 8192 && EF_DOUBLESIDED == 32768 && EF_NOSELFSHADOW == 65536 && EF_DYNAMICMODELLIGHT == 131072, "constants of crates/xrs/src/clvm/scene.rs");
_Static_assert(RF_VIEWMODEL == 1 && RF_EXTERNALMODEL == 2 && RF_DEPTHHACK == 4 && RF_ADDITIVE == 8 && RF_USEAXIS == 16 && RF_USETRANSPARENTOFFSET == 64 && RF_WORLDOBJECT == 128 && RF_FULLBRIGHT == 256 && RF_NOSHADOW == 512
	&& RF_MODELLIGHT == 4096 && RF_DYNAMICMODELLIGHT == 8192, "constants of crates/xrs/src/clvm/scene.rs");
_Static_assert(VF_MIN == 1 && VF_VIEWPORT == 7 && VF_FOV == 8 && VF_ORIGIN == 11 && VF_ANGLES == 15 && VF_DRAWWORLD == 19 && VF_DRAWCROSSHAIR == 21 && VF_CL_VIEWANGLES == 33 && VF_CL_VIEWANGLES_Z == 36 && VF_PERSPECTIVE == 200
	&& VF_CLEARSCREEN == 201 && VF_FOG_DENSITY == 202 && VF_FOG_COLOR_R == 204 && VF_FOG_ALPHA == 207 && VF_FOG_FADEDEPTH == 211 && VF_MAINVIEW == 400 && VF_MINFPS_QUALITY == 401, "constants of crates/xrs/src/clvm/view.rs");
_Static_assert(MATERIALFLAG_ALPHA == 0x2 && MATERIALFLAG_FULLBRIGHT == 0x20 && MATERIALFLAG_WALL == 0x40 && MATERIALFLAG_BLENDED == 0x1000 && MATERIALFLAG_NOSHADOW == 0x4000 && MATERIALFLAG_NOCULLFACE == 0x10000
	&& MATERIALFLAG_ALPHAGEN_VERTEX == 0x8000000 && MATERIALFLAG_VERTEXCOLOR == 0x20000000, "constants of crates/xrs/src/clvm/polygon.rs");
_Static_assert(offsetof(r_refdef_view_t, height) == offsetof(r_refdef_view_t, x) + 16 && offsetof(r_refdef_view_t, frustum_y) == offsetof(r_refdef_view_t, frustum_x) + 4 && offsetof(r_refdef_view_t, ortho_y) == offsetof(r_refdef_view_t, ortho_x) + 4
	&& offsetof(r_refdef_t, fog_fadedepth) == offsetof(r_refdef_t, fog_density) + 32, "what crates/xrs/src/clvm/view.rs takes as arrays");
_Static_assert(PROTOCOL_NEHAHRAMOVIE == 10 && MAX_EDICTS == 32768 && MAX_MODELS == 8192 && MAX_CL_STATS == 256 && MAX_FRAMEBLENDS == 8 && MAX_FRAMEGROUPBLENDS == 4 && OFS_RETURN == 1 && OFS_PARM0 == 4 && OFS_PARM5 == 19
	&& mod_alias == 3 && sizeof(prvm_vec_t) == 4, "constants of crates/xrs/src/clvm");
#if defined(__x86_64__) || defined(__aarch64__)
#define XRS_CLVM_AT(type, field, at) _Static_assert(offsetof(type, field) == (at), "layout crates/xrs/src/clvm relies on (sys.rs)")
_Static_assert(sizeof(client_state_t) == 2276264 && sizeof(entity_render_t) == 808 && sizeof(prvm_prog_t) == 377208 && sizeof(struct edict_engineprivate_s) == 904 && sizeof(skeleton_t) == 16 && sizeof(msurface_t) == 96 && sizeof(model_t) == 3272, "layout crates/xrs/src/clvm relies on (sys.rs)");
XRS_CLVM_AT(client_state_t, movecmd, 152);
XRS_CLVM_AT(client_state_t, time, 85912);
XRS_CLVM_AT(client_state_t, stats, 18584);
XRS_CLVM_AT(client_state_t, model_precache, 86080);
XRS_CLVM_AT(client_state_t, csqc_model_precache, 20296);
XRS_CLVM_AT(client_state_t, csqcrenderentities, 1792512);
XRS_CLVM_AT(client_state_t, csqcrenderentities_drawn, 1792520);
XRS_CLVM_AT(client_state_t, csqc_server2csqcentitynumber, 1800564);
XRS_CLVM_AT(client_state_t, csqc_vidvars, 20292);
XRS_CLVM_AT(client_state_t, csqc_vieworigin, 1866100);
XRS_CLVM_AT(client_state_t, csqc_viewanglesfromengine, 1866136);
XRS_CLVM_AT(client_state_t, viewangles, 20000);
XRS_CLVM_AT(client_state_t, viewentity, 1757760);
XRS_CLVM_AT(client_state_t, entities, 1792504);
XRS_CLVM_AT(client_state_t, entities_active, 1792528);
XRS_CLVM_AT(client_state_t, num_entities, 1792600);
XRS_CLVM_AT(client_state_t, scores, 1759336);
XRS_CLVM_AT(client_state_t, maxclients, 1757772);
XRS_CLVM_AT(client_state_t, intermission, 85880);
XRS_CLVM_AT(client_state_t, playerstandmins, 1792412);
XRS_CLVM_AT(client_state_t, playercrouchmaxs, 1792448);
XRS_CLVM_AT(client_state_t, movement_velocity, 20148);
XRS_CLVM_AT(client_state_t, punchangle, 20036);
XRS_CLVM_AT(client_state_t, onground, 85833);
XRS_CLVM_AT(client_state_t, inwater, 85834);
XRS_CLVM_AT(entity_render_t, matrix, 0);
XRS_CLVM_AT(entity_render_t, alpha, 128);
XRS_CLVM_AT(entity_render_t, colormod, 196);
XRS_CLVM_AT(entity_render_t, effects, 180);
XRS_CLVM_AT(entity_render_t, flags, 192);
XRS_CLVM_AT(entity_render_t, model, 144);
XRS_CLVM_AT(entity_render_t, skinnum, 188);
XRS_CLVM_AT(entity_render_t, framegroupblend, 224);
XRS_CLVM_AT(entity_render_t, frameblend, 320);
XRS_CLVM_AT(entity_render_t, skeleton, 384);
XRS_CLVM_AT(entity_render_t, shadertime, 288);
XRS_CLVM_AT(entity_render_t, userwavefunc_param, 792);
XRS_CLVM_AT(entity_render_t, custommodellight_origin, 548);
XRS_CLVM_AT(entity_render_t, render_modellight_ambient, 584);
XRS_CLVM_AT(entity_render_t, transparent_offset, 136);
XRS_CLVM_AT(prvm_prog_t, globals, 200);
XRS_CLVM_AT(prvm_prog_t, globaloffsets, 376320);
XRS_CLVM_AT(prvm_prog_t, funcoffsets, 376872);
XRS_CLVM_AT(prvm_prog_t, functions, 24);
XRS_CLVM_AT(prvm_prog_t, argc, 380);
XRS_CLVM_AT(prvm_prog_t, num_edicts, 375496);
XRS_CLVM_AT(prvm_prog_t, edicts, 375512);
XRS_CLVM_AT(prvm_prog_t, skeletons, 113152);
XRS_CLVM_AT(prvm_prog_t, error_cmd, 377192);
XRS_CLVM_AT(prvm_prog_t, ExecuteProgram, 377200);
XRS_CLVM_AT(prvm_prog_t, polygonbegin_model, 375336);
XRS_CLVM_AT(prvm_prog_t, polygonbegin_vertexdata, 375488);
XRS_CLVM_AT(prvm_prog_t, polygonbegin_guess2d, 375344);
XRS_CLVM_AT(prvm_prog_t, polygonbegin_texname, 375345);
XRS_CLVM_AT(prvm_prog_t, loaded, 377089);
XRS_CLVM_AT(prvm_prog_t, name, 377064);
XRS_CLVM_AT(prvm_prog_t, entityfields, 80);
XRS_CLVM_AT(struct edict_engineprivate_s, framegroupblend, 760);
XRS_CLVM_AT(struct edict_engineprivate_s, frameblend, 824);
XRS_CLVM_AT(struct edict_engineprivate_s, skeleton, 888);
XRS_CLVM_AT(msurface_t, num_firsttriangle, 4);
XRS_CLVM_AT(msurface_t, num_firstvertex, 12);
XRS_CLVM_AT(msurface_t, num_vertices, 8);
#endif

#endif
