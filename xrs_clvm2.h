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

// xonotic-rs: the builtins of the client's QuakeC that crates/xrs/src/clvm doesn't have (views, traces, effects,
// particles, messages) are crates/xrs/src/clvm2; those that draw are in xrs_vmdraw.h. This is the C side of it: what the
// Rust exports, and what it uses of the engine. Only for XRS_RUST, from clvm_cmds.c.

#ifndef XRS_CLVM2_H
#define XRS_CLVM2_H

#include "quakedef.h"
#include "csprogs.h"
#include "cl_collision.h"
#include "cl_particles.h"
#include "r_shadow.h"

// Env in clvm2/vm.rs, defined in clvm_cmds.c
typedef struct xrs_clvm2_env_s
{
	client_state_t *client;
	prvm_prog_t *prog;
	const protocolversion_t *protocol;
	sizebuf_t *message;
	char *readstring;

	r_refdef_view_t *view;
	r_refdef_view_t *original_view;
	r_refdef_view_t *main_view;
	float *fog;
	int *numentities;
	int *numlights;
	rtlight_t **lights;
	rtlight_t *templights;
	const float *lightmapintensity;
	const float *ambientintensity;
	matrix4x4_t *gun_nobob;
	matrix4x4_t *gun_withbob;

	const int *width;
	const int *height;
	dp_fonts_t *fonts;
	const float *drawn_color;
	const char *com_token;
	const unsigned char (*palette)[3];
	const int *image_width;
	const int *image_height;
	const int *consoleactive;
	const keydest_t *key_dest;
	const float *mouse_x;
	const float *mouse_y;
	const float *windowmouse_x;
	const float *windowmouse_y;

	const cvar_t *conwidth;
	const cvar_t *conheight;
	const cvar_t *lowres;
	const cvar_t *drawworld;
	const cvar_t *flipped;
	const cvar_t *yshearing;
	const cvar_t *viewmodel_scale;
	const cvar_t *r_fullbright;
	const cvar_t *extendtraceline;
	const cvar_t *extendtracebox;
	const cvar_t *extendmove;
	const cvar_t *stepheight;
	const cvar_t *swiminbmodels;
	const cvar_t *ric_gunshot;
	const cvar_t *readpicture_force;

	int (*set_enginestring)(prvm_prog_t *prog, const char *s);
	void (*warning)(prvm_prog_t *prog, const char *fmt, ...);
	void (*print)(const char *fmt, ...);
	void (*dprint)(const char *fmt, ...);
	unsigned int (*edict_error)(prvm_prog_t *prog, unsigned int n, const char *filename, int fileline);
	void (*edict_free)(prvm_prog_t *prog, prvm_edict_t *ed);
	size_t (*str_copy)(char *dst, const char *src, size_t dsize, const char *func, unsigned line);
	int (*str_format)(char *buffer, size_t buffersize, const char *format, ...);
	qbool (*parse_token)(const char **datapointer, qbool returnnewline);
	double (*dirtytime)(void);

	cachepic_t *(*cachepic)(const char *path, unsigned int cachepicflags);
	qbool (*pic_loaded)(cachepic_t *pic);
	int (*pic_width)(cachepic_t *pic);
	int (*pic_height)(cachepic_t *pic);
	cachepic_t *(*newpic)(const char *picname, int width, int height, unsigned char *pixels, textype_t textype, int texflags);
	unsigned char *(*load_jpeg)(const unsigned char *f, int filesize, int *miplevel);
	void (*mem_free)(void *data);
	void (*drawpic)(float x, float y, cachepic_t *pic, float width, float height, float red, float green, float blue, float alpha, int flags);
	void (*drawrotpic)(float x, float y, cachepic_t *pic, float width, float height, float org_x, float org_y, float angle, float red, float green, float blue, float alpha, int flags);
	void (*drawsuperpic)(float x, float y, cachepic_t *pic, float width, float height, const float (*corners)[6], int flags);
	void (*drawfill)(float x, float y, float width, float height, float red, float green, float blue, float alpha, int flags);
	float (*drawstring)(float x, float y, const char *text, size_t maxlen, float sizex, float sizey, float scalex, float scaley, float basered, float basegreen, float baseblue, float basealpha, int flags, int *outcolor, qbool ignorecolorcodes, const dp_font_t *fnt);
	float (*textwidth)(const char *text, size_t *maxlen, float w, float h, float sw, float sh, int *outcolor, qbool ignorecolorcodes, const dp_font_t *fnt, float maxwidth);
	void (*setcliparea)(float x, float y, float width, float height);
	dp_font_t *(*find_font)(const char *title, qbool allocate_new);
	void (*load_font)(qbool override, const char *name, dp_font_t *fnt, float scale, float voffset);

	void (*recalc_2d)(void);
	void (*shear)(const matrix4x4_t *in, matrix4x4_t *out, double maxShearAngle);
	void (*scene_clear)(void);
	void (*scene_finalize)(void);
	void (*update_view_entities)(void);
	void (*update_shading)(void);
	void (*render_view)(int fbo, rtexture_t *depthtexture, rtexture_t *colortexture, int x, int y, int width, int height);
	void (*light_update)(rtlight_t *rtlight, int isstatic, matrix4x4_t *matrix, vec3_t color, int style, const char *cubemapname, int shadow, vec_t corona, vec_t coronasizescale, vec_t ambientscale, vec_t diffusescale, vec_t specularscale, int flags);
	int (*tag_matrix)(prvm_prog_t *prog, matrix4x4_t *out, prvm_edict_t *ent, int tagindex, prvm_vec_t *returnshadingorigin);
	void (*calcrefdef)(const matrix4x4_t *entrendermatrix, const vec3_t clviewangles, qbool teleported, qbool clonground, qbool clcmdjump, float clstatsviewheight, qbool cldead, const vec3_t clvelocity);

	void (*link_edict)(prvm_edict_t *ent);
	model_t *(*model_for_name)(const char *name, qbool crash, qbool checkdisk, const char *parentname);
	void (*update_render_entity)(entity_render_t *ent);
	void (*playermove)(cl_clientmovement_state_t *s);
	void (*trace)(trace_t *out, int mode, const float *start, const float *mins, const float *maxs, const float *end, int type, prvm_edict_t *passedict, int hit, int skip, int skipmat, float extend, qbool hitnetworkbrushmodels, qbool hitnetworkplayers, int *hitnetworkentity, qbool hitcsqcentities, qbool hitsurfaces);
	int (*hitmask)(const prvm_edict_t *edict);
	int (*native_contents)(int supercontents);
	void (*lightpoint)(float *ambient, float *diffuse, float *lightdir, const vec3_t p, const int flags, float lightmapintensity, float ambientintensity);
	void (*sort_frags)(void);
	int (*sorted_player)(int index);

	qbool (*sound_origin)(int entnum, vec3_t out);
	sfx_t *(*find_sound)(const char *name);
	int (*start_sound)(int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation);
	int (*start_sound_at)(int entnum, int entchannel, sfx_t *sfx, vec3_t origin, float fvol, float attenuation, float startposition, int flags, float fspeed);
	void (*nonsolid)(const vec3_t in, vec3_t out, vec_t radius);
	void (*effect)(int effectindex, float pcount, const vec3_t originmins, const vec3_t originmaxs, const vec3_t velocitymins, const vec3_t velocitymaxs, struct entity_s *ent, int palettecolor);
	void (*trail)(int effectindex, float pcount, const vec3_t originmins, const vec3_t originmaxs, const vec3_t velocitymins, const vec3_t velocitymaxs, struct entity_s *ent, int palettecolor, qbool spawndlight, qbool spawnparticles, float tintmins[4], float tintmaxs[4], float fade);
	void (*box)(int effectindex, float pcount, const vec3_t originmins, const vec3_t originmaxs, const vec3_t velocitymins, const vec3_t velocitymaxs, struct entity_s *ent, int palettecolor, qbool spawndlight, qbool spawnparticles, float tintmins[4], float tintmaxs[4], float fade);
	void (*explosion)(const vec3_t org);
	void (*explosion2)(const vec3_t org, int colorStart, int colorLength);
	void (*lightflash)(entity_render_t *ent, matrix4x4_t *matrix, float radius, float red, float green, float blue, float decay, float lifetime, char *cubemapname, int style, int shadowenable, vec_t corona, vec_t coronasizescale, vec_t ambientscale, vec_t diffusescale, vec_t specularscale, int flags);
	void (*beam)(int ent, vec3_t start, vec3_t end, model_t *m, int lightning);
	particle_t *(*new_particle)(const vec3_t sortorigin, unsigned short ptypeindex, int pcolor1, int pcolor2, int ptex, float psize, float psizeincrease, float palpha, float palphafade, float pgravity, float pbounce, float px, float py, float pz, float pvx, float pvy, float pvz, float pairfriction, float pliquidfriction, float originjitter, float velocityjitter, qbool pqualityreduction, float lifetime, float stretch, pblend_t blendmode, porientation_t orientation, int staincolor1, int staincolor2, int staintex, float stainalpha, float stainsize, float angle, float spin, float tint[4]);
}
xrs_clvm2_env_t;

extern const xrs_clvm2_env_t xrs_clvm2_env;

void xrs_clvm2_recalcview(void);

// views and the scene (clvm2/view.rs)
void xrs_clvm2_clearscene(prvm_prog_t *prog);
#define VM_CL_R_ClearScene xrs_clvm2_clearscene
void xrs_clvm2_setview(prvm_prog_t *prog);
#define VM_CL_R_SetView xrs_clvm2_setview
void xrs_clvm2_adddynamiclight(prvm_prog_t *prog);
#define VM_CL_R_AddDynamicLight xrs_clvm2_adddynamiclight
void xrs_clvm2_renderscene(prvm_prog_t *prog);
#define VM_CL_R_RenderScene xrs_clvm2_renderscene
void xrs_clvm2_unproject(prvm_prog_t *prog);
#define VM_CL_unproject xrs_clvm2_unproject
void xrs_clvm2_project(prvm_prog_t *prog);
#define VM_CL_project xrs_clvm2_project
void xrs_clvm2_getmousepos(prvm_prog_t *prog);
#define VM_CL_getmousepos xrs_clvm2_getmousepos
void xrs_clvm2_calcrefdef(prvm_prog_t *prog);
#define VM_CL_V_CalcRefdef xrs_clvm2_calcrefdef
void xrs_clvm2_setlistener(prvm_prog_t *prog);
#define VM_CL_setlistener xrs_clvm2_setlistener
// entities and their models (clvm2/entities.rs)
void xrs_clvm2_makevectors(prvm_prog_t *prog);
#define VM_CL_makevectors xrs_clvm2_makevectors
void xrs_clvm2_setorigin(prvm_prog_t *prog);
#define VM_CL_setorigin xrs_clvm2_setorigin
void xrs_clvm2_setmodel(prvm_prog_t *prog);
#define VM_CL_setmodel xrs_clvm2_setmodel
void xrs_clvm2_setsize(prvm_prog_t *prog);
#define VM_CL_setsize xrs_clvm2_setsize
void xrs_clvm2_setmodelindex(prvm_prog_t *prog);
#define VM_CL_setmodelindex xrs_clvm2_setmodelindex
void xrs_clvm2_modelnameforindex(prvm_prog_t *prog);
#define VM_CL_modelnameforindex xrs_clvm2_modelnameforindex
void xrs_clvm2_precache_model(prvm_prog_t *prog);
#define VM_CL_precache_model xrs_clvm2_precache_model
void xrs_clvm2_makestatic(prvm_prog_t *prog);
#define VM_CL_makestatic xrs_clvm2_makestatic
void xrs_clvm2_copyentity(prvm_prog_t *prog);
#define VM_CL_copyentity xrs_clvm2_copyentity
void xrs_clvm2_runplayerphysics(prvm_prog_t *prog);
#define VM_CL_runplayerphysics xrs_clvm2_runplayerphysics
// traces and what else asks the world (clvm2/traces.rs, clvm2/walk.rs)
void xrs_clvm2_traceline(prvm_prog_t *prog);
#define VM_CL_traceline xrs_clvm2_traceline
void xrs_clvm2_tracebox(prvm_prog_t *prog);
#define VM_CL_tracebox xrs_clvm2_tracebox
void xrs_clvm2_tracetoss(prvm_prog_t *prog);
#define VM_CL_tracetoss xrs_clvm2_tracetoss
void xrs_clvm2_droptofloor(prvm_prog_t *prog);
#define VM_CL_droptofloor xrs_clvm2_droptofloor
void xrs_clvm2_checkbottom(prvm_prog_t *prog);
#define VM_CL_checkbottom xrs_clvm2_checkbottom
void xrs_clvm2_walkmove(prvm_prog_t *prog);
#define VM_CL_walkmove xrs_clvm2_walkmove
void xrs_clvm2_pointcontents(prvm_prog_t *prog);
#define VM_CL_pointcontents xrs_clvm2_pointcontents
void xrs_clvm2_checkpvs(prvm_prog_t *prog);
#define VM_CL_checkpvs xrs_clvm2_checkpvs
void xrs_clvm2_getlight(prvm_prog_t *prog);
#define VM_CL_getlight xrs_clvm2_getlight
void xrs_clvm2_lightstyle(prvm_prog_t *prog);
#define VM_CL_lightstyle xrs_clvm2_lightstyle
// messages, stats, players (clvm2/message.rs)
void xrs_clvm2_getstatf(prvm_prog_t *prog);
#define VM_CL_getstatf xrs_clvm2_getstatf
void xrs_clvm2_getstati(prvm_prog_t *prog);
#define VM_CL_getstati xrs_clvm2_getstati
void xrs_clvm2_getstats(prvm_prog_t *prog);
#define VM_CL_getstats xrs_clvm2_getstats
void xrs_clvm2_getplayerkey(prvm_prog_t *prog);
#define VM_CL_getplayerkey xrs_clvm2_getplayerkey
void xrs_clvm2_readbyte(prvm_prog_t *prog);
#define VM_CL_ReadByte xrs_clvm2_readbyte
void xrs_clvm2_readchar(prvm_prog_t *prog);
#define VM_CL_ReadChar xrs_clvm2_readchar
void xrs_clvm2_readshort(prvm_prog_t *prog);
#define VM_CL_ReadShort xrs_clvm2_readshort
void xrs_clvm2_readlong(prvm_prog_t *prog);
#define VM_CL_ReadLong xrs_clvm2_readlong
void xrs_clvm2_readcoord(prvm_prog_t *prog);
#define VM_CL_ReadCoord xrs_clvm2_readcoord
void xrs_clvm2_readangle(prvm_prog_t *prog);
#define VM_CL_ReadAngle xrs_clvm2_readangle
void xrs_clvm2_readstring(prvm_prog_t *prog);
#define VM_CL_ReadString xrs_clvm2_readstring
void xrs_clvm2_readfloat(prvm_prog_t *prog);
#define VM_CL_ReadFloat xrs_clvm2_readfloat
void xrs_clvm2_readpicture(prvm_prog_t *prog);
#define VM_CL_ReadPicture xrs_clvm2_readpicture
// sounds and effects (clvm2/effects.rs)
void xrs_clvm2_sound(prvm_prog_t *prog);
#define VM_CL_sound xrs_clvm2_sound
void xrs_clvm2_pointsound(prvm_prog_t *prog);
#define VM_CL_pointsound xrs_clvm2_pointsound
void xrs_clvm2_trailparticles(prvm_prog_t *prog);
#define VM_CL_trailparticles xrs_clvm2_trailparticles
void xrs_clvm2_pointparticles(prvm_prog_t *prog);
#define VM_CL_pointparticles xrs_clvm2_pointparticles
void xrs_clvm2_boxparticles(prvm_prog_t *prog);
#define VM_CL_boxparticles xrs_clvm2_boxparticles
void xrs_clvm2_te_blood(prvm_prog_t *prog);
#define VM_CL_te_blood xrs_clvm2_te_blood
void xrs_clvm2_te_bloodshower(prvm_prog_t *prog);
#define VM_CL_te_bloodshower xrs_clvm2_te_bloodshower
void xrs_clvm2_te_explosionrgb(prvm_prog_t *prog);
#define VM_CL_te_explosionrgb xrs_clvm2_te_explosionrgb
void xrs_clvm2_te_spark(prvm_prog_t *prog);
#define VM_CL_te_spark xrs_clvm2_te_spark
void xrs_clvm2_te_gunshotquad(prvm_prog_t *prog);
#define VM_CL_te_gunshotquad xrs_clvm2_te_gunshotquad
void xrs_clvm2_te_spikequad(prvm_prog_t *prog);
#define VM_CL_te_spikequad xrs_clvm2_te_spikequad
void xrs_clvm2_te_superspikequad(prvm_prog_t *prog);
#define VM_CL_te_superspikequad xrs_clvm2_te_superspikequad
void xrs_clvm2_te_explosionquad(prvm_prog_t *prog);
#define VM_CL_te_explosionquad xrs_clvm2_te_explosionquad
void xrs_clvm2_te_smallflash(prvm_prog_t *prog);
#define VM_CL_te_smallflash xrs_clvm2_te_smallflash
void xrs_clvm2_te_customflash(prvm_prog_t *prog);
#define VM_CL_te_customflash xrs_clvm2_te_customflash
void xrs_clvm2_te_gunshot(prvm_prog_t *prog);
#define VM_CL_te_gunshot xrs_clvm2_te_gunshot
void xrs_clvm2_te_spike(prvm_prog_t *prog);
#define VM_CL_te_spike xrs_clvm2_te_spike
void xrs_clvm2_te_superspike(prvm_prog_t *prog);
#define VM_CL_te_superspike xrs_clvm2_te_superspike
void xrs_clvm2_te_explosion(prvm_prog_t *prog);
#define VM_CL_te_explosion xrs_clvm2_te_explosion
void xrs_clvm2_te_tarexplosion(prvm_prog_t *prog);
#define VM_CL_te_tarexplosion xrs_clvm2_te_tarexplosion
void xrs_clvm2_te_wizspike(prvm_prog_t *prog);
#define VM_CL_te_wizspike xrs_clvm2_te_wizspike
void xrs_clvm2_te_knightspike(prvm_prog_t *prog);
#define VM_CL_te_knightspike xrs_clvm2_te_knightspike
void xrs_clvm2_te_lavasplash(prvm_prog_t *prog);
#define VM_CL_te_lavasplash xrs_clvm2_te_lavasplash
void xrs_clvm2_te_teleport(prvm_prog_t *prog);
#define VM_CL_te_teleport xrs_clvm2_te_teleport
void xrs_clvm2_te_explosion2(prvm_prog_t *prog);
#define VM_CL_te_explosion2 xrs_clvm2_te_explosion2
void xrs_clvm2_te_lightning1(prvm_prog_t *prog);
#define VM_CL_te_lightning1 xrs_clvm2_te_lightning1
void xrs_clvm2_te_lightning2(prvm_prog_t *prog);
#define VM_CL_te_lightning2 xrs_clvm2_te_lightning2
void xrs_clvm2_te_lightning3(prvm_prog_t *prog);
#define VM_CL_te_lightning3 xrs_clvm2_te_lightning3
void xrs_clvm2_te_beam(prvm_prog_t *prog);
#define VM_CL_te_beam xrs_clvm2_te_beam
void xrs_clvm2_te_plasmaburn(prvm_prog_t *prog);
#define VM_CL_te_plasmaburn xrs_clvm2_te_plasmaburn
void xrs_clvm2_te_flamejet(prvm_prog_t *prog);
#define VM_CL_te_flamejet xrs_clvm2_te_flamejet
// DP_CSQC_SPAWNPARTICLE (clvm2/theme.rs)
void xrs_clvm2_initparticlespawner(prvm_prog_t *prog);
#define VM_CL_InitParticleSpawner xrs_clvm2_initparticlespawner
void xrs_clvm2_resetparticle(prvm_prog_t *prog);
#define VM_CL_ResetParticle xrs_clvm2_resetparticle
void xrs_clvm2_particletheme(prvm_prog_t *prog);
#define VM_CL_ParticleTheme xrs_clvm2_particletheme
void xrs_clvm2_particlethemesave(prvm_prog_t *prog);
#define VM_CL_ParticleThemeSave xrs_clvm2_particlethemesave
void xrs_clvm2_particlethemefree(prvm_prog_t *prog);
#define VM_CL_ParticleThemeFree xrs_clvm2_particlethemefree
void xrs_clvm2_spawnparticle(prvm_prog_t *prog);
#define VM_CL_SpawnParticle xrs_clvm2_spawnparticle
void xrs_clvm2_spawnparticledelayed(prvm_prog_t *prog);
#define VM_CL_SpawnParticleDelayed xrs_clvm2_spawnparticledelayed

_Static_assert(sizeof(xrs_clvm2_env_t) == 105 * sizeof(void *), "layout crates/xrs/src/clvm2 relies on (Env)");
_Static_assert(OFS_PARM7 == 25 && MAX_EDICTS == 32768 && MAX_MODELS == 8192 && MAX_CL_STATS == 256 && MAX_LIGHTSTYLES == 256 && MAX_STYLESTRING == 64 && MAX_DLIGHTS == 256 && MAX_INPUTLINE == 16384 && VM_TEMPSTRING_MAXSIZE == 16384
	&& MAX_QPATH == 128 && MAX_FONT_FALLBACKS == 3 && MAX_FONT_SIZES == 16, "constants of crates/xrs/src/clvm2");
_Static_assert(DRAWFLAG_NUMFLAGS == 5 && CACHEPICFLAG_NOTPERSISTENT == 1 && CACHEPICFLAG_QUIET == 2 && CACHEPICFLAG_MIPMAP == 32 && CACHEPICFLAG_FAILONMISSING == 256, "constants of crates/xrs/src/clvm2/draw.rs");
_Static_assert(TEXTYPE_BGRA == 3 && TEXF_CLAMP == 32, "constants of crates/xrs/src/clvm2/message.rs");
_Static_assert(PFLAGS_NOSHADOW == 1 && PFLAGS_CORONA == 2 && PFLAGS_FULLDYNAMIC == 128 && LIGHTFLAG_NORMALMODE == 1 && LIGHTFLAG_REALTIMEMODE == 2 && key_game == 0, "constants of crates/xrs/src/clvm2/view.rs");
_Static_assert(RF_USEAXIS == 16 && EF_ADDITIVE == 32 && EF_FULLBRIGHT == 512 && EF_NOSHADOW == 4096 && EF_NODEPTHTEST == 8192 && EF_DOUBLESIDED == 32768 && RENDER_SHADOW == 65536 && RENDER_LIGHT == 131072 && RENDER_NODEPTHTEST == 1048576
	&& RENDER_ADDITIVE == 2097152 && RENDER_DOUBLESIDED == 4194304, "constants of crates/xrs/src/clvm2/entities.rs");
_Static_assert(MOVE_NORMAL == 0 && MOVE_NOMONSTERS == 1 && MOVE_WORLDONLY == 3 && FL_FLY == 1 && FL_SWIM == 2 && FL_ONGROUND == 512 && FL_PARTIALGROUND == 1024 && SUPERCONTENTS_SOLID == 1 && SUPERCONTENTS_BODY == 32 && SUPERCONTENTS_LIQUIDSMASK == 14
	&& LP_LIGHTMAP == 1, "constants of crates/xrs/src/clvm2/traces.rs and walk.rs");
_Static_assert(CHANNELFLAG_RELIABLE == 1 && CHANNELFLAG_FORCELOOP == 2 && CHANNELFLAG_PAUSED == 8 && CHANNELFLAG_FULLVOLUME == 16 && EFFECT_TE_GUNSHOT == 1 && EFFECT_TE_SPARK == 18 && EFFECT_TE_PLASMABURN == 19, "constants of crates/xrs/src/clvm2/effects.rs");
_Static_assert(pt_static == 2 && PBLEND_ADD == 1 && PARTICLE_BILLBOARD == 0, "constants of crates/xrs/src/clvm2/theme.rs");
#if defined(__x86_64__) || defined(__aarch64__)
#define XRS_CLVM2_AT(type, field, at) _Static_assert(offsetof(type, field) == (at), "layout crates/xrs/src/clvm2 relies on")
_Static_assert(sizeof(r_refdef_view_t) == 724 && sizeof(rtlight_t) == 720 && sizeof(dp_font_t) == 18704 && sizeof(entity_t) == 1440 && sizeof(cl_clientmovement_state_t) == 216 && sizeof(trace_t) == 144 && sizeof(scoreboard_t) == 1576
	&& sizeof(lightstyle_t) == 68 && sizeof(dp_fonts_t) == 16, "layout crates/xrs/src/clvm2 relies on");
XRS_CLVM2_AT(r_refdef_view_t, frustum_x, 364);
XRS_CLVM2_AT(r_refdef_view_t, frustum_y, 368);
XRS_CLVM2_AT(r_refdef_view_t, useperspective, 420);
XRS_CLVM2_AT(r_refdef_view_t, ortho_x, 428);
XRS_CLVM2_AT(r_refdef_view_t, ortho_y, 432);
XRS_CLVM2_AT(r_refdef_view_t, x, 436);
XRS_CLVM2_AT(r_refdef_view_t, y, 440);
XRS_CLVM2_AT(r_refdef_view_t, width, 448);
XRS_CLVM2_AT(r_refdef_view_t, height, 452);
XRS_CLVM2_AT(r_refdef_view_t, isoverlay, 709);
XRS_CLVM2_AT(r_refdef_view_t, ismain, 710);
XRS_CLVM2_AT(r_refdef_view_t, quality, 720);
_Static_assert(offsetof(r_refdef_t, fog_red) == offsetof(r_refdef_t, fog_density) + 4 && offsetof(r_refdef_t, fog_alpha) == offsetof(r_refdef_t, fog_density) + 16 && offsetof(r_refdef_t, fog_start) == offsetof(r_refdef_t, fog_density) + 20
	&& offsetof(r_refdef_t, fog_end) == offsetof(r_refdef_t, fog_density) + 24 && offsetof(r_refdef_t, fog_height) == offsetof(r_refdef_t, fog_density) + 28 && offsetof(r_refdef_t, fog_fadedepth) == offsetof(r_refdef_t, fog_density) + 32, "layout of Fog in crates/xrs/src/clvm2/view.rs");
XRS_CLVM2_AT(dp_font_t, title, 17548);
XRS_CLVM2_AT(particle_t, delayedspawn, 84);
#endif

#endif
