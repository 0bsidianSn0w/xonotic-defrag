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
// xonotic-rs: crates/xrs/src/clmain, called by cl_main.c and view.c: what the client does to its world each frame.
// Only with XRS_RUST.

#ifndef XRS_CLMAIN_H
#define XRS_CLMAIN_H

#include "r_shadow.h"
#include "xrs_ents.h"

// what relinking reads besides cl (Frame in clmain.rs)
typedef struct xrs_clframe_s
{
	xrs_entrender_t ent;
	r_refdef_scene_t *scene;
	const matrix4x4_t *view;
	const unsigned char *palette_rgb; // [256][3]
	entity_render_t *scenemesh;
	void (*rtlight)(rtlight_t *rtlight, int isstatic, matrix4x4_t *matrix, vec3_t color, int style, const char *cubemapname, int shadow, vec_t corona, vec_t coronasizescale, vec_t ambientscale, vec_t diffusescale, vec_t specularscale, int flags);
	void (*particletrail)(int effectindex, float pcount, const vec3_t originmins, const vec3_t originmaxs, const vec3_t velocitymins, const vec3_t velocitymaxs, entity_t *ent, int palettecolor, qbool spawndlight, qbool spawnparticles, float tintmins[4], float tintmaxs[4], float fade);
	int flags; // XRS_CLFRAME_*
}
xrs_clframe_t;
#define XRS_CLFRAME_NEXUIZ 1
#define XRS_CLFRAME_BEAM_POSITIONHACK 2
#define XRS_CLFRAME_BEAM_AIMHACK 4
#define XRS_CLFRAME_BEAM_LIGHTATEND 8
#define XRS_CLFRAME_BEAM_POLYGONS 16
#define XRS_CLFRAME_DYNAMICLIGHTS 32
#define XRS_CLFRAME_LERPSTYLES 64
#define XRS_CLFRAME_DRAWEFFECTS 128

// what CL_UpdateEntityShading reads (Shading in clmain/shading.rs)
typedef struct xrs_shading_s
{
	const client_state_t *client;
	const r_refdef_scene_t *scene;
	void (*lightpoint)(float *ambient, float *diffuse, float *lightdir, const float *p, int flags);
	float glowintensity;
	float sprite_pushback;
	float directed_ambient;
	float directed_diffuse;
	float directed_pitch;
	qbool fullbright;
	qbool directed;
	qbool directed_pitch_relative;
	qbool lightgrid;
	qbool lightgrid_world;
	qbool lightgrid_bsp;
}
xrs_shading_t;

// the cvars of V_CalcRefdefUsing (ViewCvars in clmain/view.rs, in the same order)
typedef struct xrs_viewcvars_s
{
	const cvar_t *viewmodel_scale;
	const cvar_t *yshearing;
	const cvar_t *stairsmoothspeed;
	const cvar_t *smoothviewheight;
	const cvar_t *chase_active;
	const cvar_t *chase_back;
	const cvar_t *chase_up;
	const cvar_t *chase_pitchangle;
	const cvar_t *chase_overhead;
	const cvar_t *chase_stevie;
	const cvar_t *deathtilt;
	const cvar_t *deathtiltangle;
	const cvar_t *followmodel;
	const cvar_t *follow_side_speed;
	const cvar_t *follow_side_limit;
	const cvar_t *follow_side_highpass1;
	const cvar_t *follow_side_highpass;
	const cvar_t *follow_side_lowpass;
	const cvar_t *follow_up_speed;
	const cvar_t *follow_up_limit;
	const cvar_t *follow_up_highpass1;
	const cvar_t *follow_up_highpass;
	const cvar_t *follow_up_lowpass;
	const cvar_t *leanmodel;
	const cvar_t *lean_side_speed;
	const cvar_t *lean_side_limit;
	const cvar_t *lean_side_highpass1;
	const cvar_t *lean_side_highpass;
	const cvar_t *lean_side_lowpass;
	const cvar_t *lean_up_speed;
	const cvar_t *lean_up_limit;
	const cvar_t *lean_up_highpass1;
	const cvar_t *lean_up_highpass;
	const cvar_t *lean_up_lowpass;
	const cvar_t *bob;
	const cvar_t *bobcycle;
	const cvar_t *bobup;
	const cvar_t *bob2;
	const cvar_t *bob2cycle;
	const cvar_t *bob2smooth;
	const cvar_t *bobfall;
	const cvar_t *bobfallcycle;
	const cvar_t *bobfallminspeed;
	const cvar_t *bob_limit;
	const cvar_t *bob_limit_heightcheck;
	const cvar_t *bob_limit_heightcheck_liquids;
	const cvar_t *bob_velocity_limit;
	const cvar_t *bobmodel;
	const cvar_t *bobmodel_side;
	const cvar_t *bobmodel_up;
	const cvar_t *bobmodel_classic;
	const cvar_t *bobmodel_speed;
	const cvar_t *viewmodel_quake;
	const cvar_t *viewsize;
	const cvar_t *rollangle;
	const cvar_t *rollspeed;
	const cvar_t *kicktime;
	const cvar_t *idlescale;
	const cvar_t *ipitch_cycle;
	const cvar_t *iyaw_cycle;
	const cvar_t *iroll_cycle;
	const cvar_t *ipitch_level;
	const cvar_t *iyaw_level;
	const cvar_t *iroll_level;
}
xrs_viewcvars_t;

// what V_CalcRefdefUsing works on besides its arguments (View in clmain/view.rs)
typedef struct xrs_view_s
{
	client_state_t *client;
	const xrs_viewcvars_t *cvars;
	matrix4x4_t *matrix;
	matrix4x4_t *gun_nobob;
	matrix4x4_t *gun_withbob;
	float *viewheight;
	float *damage_time;
	int *punchangle_applied;
	float damage_roll;
	float damage_pitch;
	qbool quakeworld;
	qbool goodvsbad2;
}
xrs_view_t;

// what V_CalcViewBlend works on (Blend in clmain/flash.rs)
typedef struct xrs_viewblend_s
{
	client_state_t *client;
	float *viewblend; // [4]
	float *frustumscale; // [2]
	const float *vcshift; // [4]
	int supercontents;
	float waterwarp;
	float polyblend;
	float deathfade;
	qbool transfusion;
	qbool srgb;
}
xrs_viewblend_t;

// the Rust side, for cl_main.c
void xrs_cl_reset(client_state_t *c, qbool drawworld, qbool nexuiz);
void xrs_cl_default_states(entity_t *entities, int from, int to);
void xrs_cl_moved_csqc(r_refdef_scene_t *scene, const entity_render_t *from, int count, entity_render_t *to);
entity_render_t *xrs_cl_new_tempentity(r_refdef_scene_t *scene, double shadertime);
void xrs_cl_effect(client_state_t *c, const float *origin, model_t *model, int startframe, int framecount, float framerate);
// scales: corona size, ambient, diffuse, specular
void xrs_cl_alloc_lightflash(client_state_t *c, entity_render_t *ent, const matrix4x4_t *matrix, float radius, const float *color, float decay, float lifetime, const char *cubemapname, int style, int shadow, float corona, const float *scales, int flags);
void xrs_cl_decay_lightflashes(client_state_t *c, qbool radius, qbool brightness);
void xrs_cl_update_view_entities(const xrs_entrender_t *r);
void xrs_cl_update_collision_entities(const xrs_entrender_t *r);
void xrs_cl_update_entities(const xrs_clframe_t *f);
void xrs_cl_beam_positions(const client_state_t *c, const matrix4x4_t *view, qbool positionhack, qbool aimhack, const beam_t *b, float *start, float *end);
void xrs_cl_relink(const xrs_clframe_t *f, int drawmask);
void xrs_cl_shading(const xrs_shading_t *s);
// and for view.c
void xrs_v_drift_pitch(client_state_t *c, qbool blocked, float forwardspeed, float centermove, float centerspeed);
float xrs_v_damage(client_state_t *c, int armor, int blood);
void xrs_v_fade_flashes(client_state_t *c);
void xrs_v_blend(const xrs_viewblend_t *b);
void xrs_v_calcrefdef(const xrs_view_t *v, const matrix4x4_t *entrendermatrix, const float *clviewangles, qbool teleported, qbool clonground, qbool clcmdjump, float clstatsviewheight, qbool cldead, const float *clvelocity);

// what it calls (cl_main.c, view.c)
void xrs_clmain_entityparticles(const entity_t *e);
void xrs_clmain_resetdecals(decalsystem_t *d);
void xrs_clmain_beampolygons(const beam_t *b);
void xrs_clmain_nonsolid(float *origin);
void xrs_clmain_muzzletrace(const float *start, const float *end, double *endpos);
void xrs_view_trace(const float *start, const float *end, qbool liquids, double *end_and_fraction, float *normal);
void xrs_view_shear(matrix4x4_t *m, float maxangle);

// the layouts and constants the Rust relies on, besides those in xrs_ents.h
#define XRS_CLMAIN_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/clmain relies on")
#define XRS_CLMAIN_AT(t, f, o) XRS_CLMAIN_LAYOUT(offsetof(t, f) == (o))
XRS_CLMAIN_LAYOUT(sizeof(xrs_clframe_t) == 128 && sizeof(xrs_shading_t) == 56 && sizeof(xrs_view_t) == 80 && sizeof(xrs_viewblend_t) == 56);
_Static_assert(sizeof(xrs_viewcvars_t) == 64 * sizeof(void *), "crates/xrs/src/clmain/view.rs has these cvars");
XRS_CLMAIN_LAYOUT(sizeof(client_state_t) == 2276264);
XRS_CLMAIN_AT(client_state_t, movecmd, 152); XRS_CLMAIN_AT(client_state_t, statsf, 19608); XRS_CLMAIN_AT(client_state_t, stairsmoothz, 19760); XRS_CLMAIN_AT(client_state_t, stairsmoothtime, 19768);
XRS_CLMAIN_AT(client_state_t, cshifts, 19776); XRS_CLMAIN_AT(client_state_t, gunangles_prev, 20164); XRS_CLMAIN_AT(client_state_t, gunangles_adjustment_highpass, 20200);
XRS_CLMAIN_AT(client_state_t, gunorg_prev, 20212); XRS_CLMAIN_AT(client_state_t, gunorg_adjustment_highpass, 20248); XRS_CLMAIN_AT(client_state_t, pitchvel, 20264);
XRS_CLMAIN_AT(client_state_t, nodrift, 20268); XRS_CLMAIN_AT(client_state_t, driftmove, 20272); XRS_CLMAIN_AT(client_state_t, laststop, 20280); XRS_CLMAIN_AT(client_state_t, sensitivityscale, 20288);
XRS_CLMAIN_AT(client_state_t, csqc_vidvars, 20292); XRS_CLMAIN_AT(client_state_t, csqc_model_precache, 20296); XRS_CLMAIN_AT(client_state_t, onground, 85833);
XRS_CLMAIN_AT(client_state_t, oldonground, 85835); XRS_CLMAIN_AT(client_state_t, lastongroundtime, 85840); XRS_CLMAIN_AT(client_state_t, hitgroundtime, 85848);
XRS_CLMAIN_AT(client_state_t, bob2_smooth, 85856); XRS_CLMAIN_AT(client_state_t, bobfall_speed, 85860); XRS_CLMAIN_AT(client_state_t, bobfall_swing, 85864);
XRS_CLMAIN_AT(client_state_t, calcrefdef_prevtime, 85872); XRS_CLMAIN_AT(client_state_t, oldtime, 85920); XRS_CLMAIN_AT(client_state_t, realframetime, 85928);
XRS_CLMAIN_AT(client_state_t, deathfade, 86068); XRS_CLMAIN_AT(client_state_t, faceanimtime, 19756); XRS_CLMAIN_AT(client_state_t, worldmodel, 1757880);
XRS_CLMAIN_AT(client_state_t, playerstandmins, 1792412); XRS_CLMAIN_AT(client_state_t, max_static_entities, 1792472); XRS_CLMAIN_AT(client_state_t, max_effects, 1792476);
XRS_CLMAIN_AT(client_state_t, max_beams, 1792480); XRS_CLMAIN_AT(client_state_t, max_dlights, 1792484); XRS_CLMAIN_AT(client_state_t, max_lightstyle, 1792488);
XRS_CLMAIN_AT(client_state_t, max_brushmodel_entities, 1792492); XRS_CLMAIN_AT(client_state_t, max_particles, 1792496); XRS_CLMAIN_AT(client_state_t, static_entities, 1792536);
XRS_CLMAIN_AT(client_state_t, effects, 1792544); XRS_CLMAIN_AT(client_state_t, beams, 1792552); XRS_CLMAIN_AT(client_state_t, dlights, 1792560); XRS_CLMAIN_AT(client_state_t, lightstyle, 1792568);
XRS_CLMAIN_AT(client_state_t, brushmodel_entities, 1792576); XRS_CLMAIN_AT(client_state_t, num_static_entities, 1792604); XRS_CLMAIN_AT(client_state_t, num_brushmodel_entities, 1792608);
XRS_CLMAIN_AT(client_state_t, num_effects, 1792612); XRS_CLMAIN_AT(client_state_t, num_beams, 1792616); XRS_CLMAIN_AT(client_state_t, num_dlights, 1792620);
XRS_CLMAIN_AT(client_state_t, movevars_timescale, 1794016); XRS_CLMAIN_AT(client_state_t, movevars_stepheight, 1794064); XRS_CLMAIN_AT(client_state_t, qw_modelindex_spike, 1794136);
XRS_CLMAIN_AT(client_state_t, qw_modelindex_flag, 1794144); XRS_CLMAIN_AT(client_state_t, qw_intermission_origin, 1794152); XRS_CLMAIN_AT(client_state_t, qw_intermission_angles, 1794164);
XRS_CLMAIN_AT(client_state_t, qw_num_nails, 1794176); XRS_CLMAIN_AT(client_state_t, qw_nails, 1794180); XRS_CLMAIN_AT(client_state_t, qw_weaponkick, 1800300);
XRS_CLMAIN_AT(client_state_t, csqc_vieworiginfromengine, 1866124); XRS_CLMAIN_AT(client_state_t, csqc_viewanglesfromengine, 1866136);
XRS_CLMAIN_AT(client_state_t, csqc_viewmodelmatrixfromengine, 1866148); XRS_CLMAIN_AT(client_state_t, view_underwater, 2276256);
XRS_CLMAIN_LAYOUT(sizeof(entity_render_t) == 808);
XRS_CLMAIN_AT(entity_render_t, custommodellight_ambient, 512); XRS_CLMAIN_AT(entity_render_t, custommodellight_origin, 548); XRS_CLMAIN_AT(entity_render_t, render_fullbright, 560);
XRS_CLMAIN_AT(entity_render_t, render_glowmod, 572); XRS_CLMAIN_AT(entity_render_t, render_modellight_ambient, 584); XRS_CLMAIN_AT(entity_render_t, render_modellight_diffuse, 596);
XRS_CLMAIN_AT(entity_render_t, render_modellight_lightdir_world, 608); XRS_CLMAIN_AT(entity_render_t, render_modellight_lightdir_local, 620);
XRS_CLMAIN_AT(entity_render_t, render_modellight_specular, 632); XRS_CLMAIN_AT(entity_render_t, render_lightmap_ambient, 644); XRS_CLMAIN_AT(entity_render_t, render_lightmap_diffuse, 656);
XRS_CLMAIN_AT(entity_render_t, render_lightmap_specular, 668); XRS_CLMAIN_AT(entity_render_t, render_rtlight_diffuse, 680); XRS_CLMAIN_AT(entity_render_t, render_rtlight_specular, 692);
XRS_CLMAIN_AT(entity_render_t, render_modellight_forced, 704); XRS_CLMAIN_AT(entity_render_t, render_rtlight_disabled, 705); XRS_CLMAIN_AT(entity_render_t, render_lightgrid, 706);
XRS_CLMAIN_AT(entity_render_t, decalsystem, 712);
XRS_CLMAIN_LAYOUT(sizeof(dlight_t) == 976);
XRS_CLMAIN_AT(dlight_t, die, 0); XRS_CLMAIN_AT(dlight_t, ent, 8); XRS_CLMAIN_AT(dlight_t, origin, 16); XRS_CLMAIN_AT(dlight_t, matrix, 40); XRS_CLMAIN_AT(dlight_t, color, 104);
XRS_CLMAIN_AT(dlight_t, cubemapname, 116); XRS_CLMAIN_AT(dlight_t, radius, 184); XRS_CLMAIN_AT(dlight_t, decay, 188); XRS_CLMAIN_AT(dlight_t, intensity, 192);
XRS_CLMAIN_AT(dlight_t, initialradius, 196); XRS_CLMAIN_AT(dlight_t, initialcolor, 200); XRS_CLMAIN_AT(dlight_t, style, 212); XRS_CLMAIN_AT(dlight_t, shadow, 216); XRS_CLMAIN_AT(dlight_t, corona, 220);
XRS_CLMAIN_AT(dlight_t, coronasizescale, 224); XRS_CLMAIN_AT(dlight_t, specularscale, 236); XRS_CLMAIN_AT(dlight_t, flags, 240); XRS_CLMAIN_AT(dlight_t, rtlight, 256);
XRS_CLMAIN_LAYOUT(sizeof(cl_effect_t) == 72);
XRS_CLMAIN_AT(cl_effect_t, active, 0); XRS_CLMAIN_AT(cl_effect_t, origin, 4); XRS_CLMAIN_AT(cl_effect_t, starttime, 16); XRS_CLMAIN_AT(cl_effect_t, framerate, 24);
XRS_CLMAIN_AT(cl_effect_t, model, 32); XRS_CLMAIN_AT(cl_effect_t, startframe, 40); XRS_CLMAIN_AT(cl_effect_t, endframe, 44); XRS_CLMAIN_AT(cl_effect_t, frame, 48);
XRS_CLMAIN_AT(cl_effect_t, frame1time, 56); XRS_CLMAIN_AT(cl_effect_t, frame2time, 64);
XRS_CLMAIN_LAYOUT(sizeof(beam_t) == 48);
XRS_CLMAIN_AT(beam_t, entity, 0); XRS_CLMAIN_AT(beam_t, lightning, 4); XRS_CLMAIN_AT(beam_t, model, 8); XRS_CLMAIN_AT(beam_t, endtime, 16); XRS_CLMAIN_AT(beam_t, start, 20);
XRS_CLMAIN_AT(beam_t, end, 32);
XRS_CLMAIN_LAYOUT(sizeof(lightstyle_t) == 68);
XRS_CLMAIN_AT(lightstyle_t, length, 0); XRS_CLMAIN_AT(lightstyle_t, map, 4);
XRS_CLMAIN_LAYOUT(sizeof(cshift_t) == 20);
XRS_CLMAIN_AT(cshift_t, destcolor, 0); XRS_CLMAIN_AT(cshift_t, percent, 12); XRS_CLMAIN_AT(cshift_t, alphafade, 16);
XRS_CLMAIN_LAYOUT(sizeof(usercmd_t) == 144);
XRS_CLMAIN_AT(usercmd_t, forwardmove, 12); XRS_CLMAIN_AT(usercmd_t, time, 96);
XRS_CLMAIN_LAYOUT(sizeof(model_t) == 3272);
XRS_CLMAIN_AT(model_t, lit, 3260); XRS_CLMAIN_AT(model_t, data_textures, 568); XRS_CLMAIN_AT(model_t, TraceBox, 1104); XRS_CLMAIN_AT(model_t, brush, 1168); XRS_CLMAIN_AT(model_t, brushq3, 2888);
XRS_CLMAIN_AT(model_t, sprite, 1152);
XRS_CLMAIN_LAYOUT(sizeof(cvar_t) == 128);
XRS_CLMAIN_AT(cvar_t, integer, 32); XRS_CLMAIN_AT(cvar_t, value, 36);
XRS_CLMAIN_LAYOUT(sizeof(r_refdef_scene_t) == 187984); XRS_CLMAIN_AT(r_refdef_scene_t, worldentity, 8); XRS_CLMAIN_AT(r_refdef_scene_t, entities, 24); XRS_CLMAIN_AT(r_refdef_scene_t, numentities, 32); XRS_CLMAIN_AT(r_refdef_scene_t, tempentities, 40);
XRS_CLMAIN_AT(r_refdef_scene_t, numtempentities, 48); XRS_CLMAIN_AT(r_refdef_scene_t, expandtempentities, 56); XRS_CLMAIN_AT(r_refdef_scene_t, lights, 64); XRS_CLMAIN_AT(r_refdef_scene_t, templights, 2112); XRS_CLMAIN_AT(r_refdef_scene_t, numlights, 186432);
XRS_CLMAIN_AT(r_refdef_scene_t, rtlightstylevalue, 186436); XRS_CLMAIN_AT(r_refdef_scene_t, lightstylevalue, 187460); XRS_CLMAIN_AT(r_refdef_scene_t, ambientintensity, 187972);
XRS_CLMAIN_LAYOUT(offsetof(r_refdef_t, frustumscale_y) == offsetof(r_refdef_t, frustumscale_x) + 4);
_Static_assert(MAX_DLIGHTS == 256 && MAX_LIGHTSTYLES == 256 && MAX_STYLESTRING == 64 && NUM_CSHIFTS == 5 && MAX_ENTITIES_INITIAL == 256 && MAX_STATICENTITIES == 4096 && MAX_EFFECTS == 256 && MAX_BEAMS == 256 && MAX_PARTICLES_INITIAL == 8192, "constants crates/xrs/src/clmain relies on");
_Static_assert(CSHIFT_CONTENTS == 0 && CSHIFT_DAMAGE == 1 && CSHIFT_BONUS == 2 && CSHIFT_POWERUP == 3 && CSHIFT_VCSHIFT == 4 && STAT_HEALTH == 0 && STAT_ITEMS == 15 && IT_INVISIBILITY == 524288 && IT_INVULNERABILITY == 1048576 && IT_SUIT == 2097152 && IT_QUAD == 4194304, "constants crates/xrs/src/clmain relies on");
_Static_assert(EFFECT_EF_FLAME == 16 && EFFECT_EF_STARDUST == 24 && EF_BRIGHTFIELD == 1 && EF_NODRAW == 16 && EF_ADDITIVE == 32 && EF_FULLBRIGHT == 512 && EF_FLAME == 1024 && EF_STARDUST == 2048 && EF_NOSHADOW == 4096 && EF_NODEPTHTEST == 8192 && INTEF_FLAG1QW == 1 && INTEF_FLAG2QW == 2, "constants crates/xrs/src/clmain relies on");
_Static_assert(RENDER_VIEWMODEL == 4 && RENDER_CUSTOMIZEDMODELLIGHT == 4096 && RENDER_SHADOW == 65536 && RENDER_LIGHT == 131072 && PFLAGS_NOSHADOW == 1 && PFLAGS_CORONA == 2 && PFLAGS_FULLDYNAMIC == 128 && LIGHTFLAG_NORMALMODE == 1 && LIGHTFLAG_REALTIMEMODE == 2, "constants crates/xrs/src/clmain relies on");
_Static_assert(LP_LIGHTMAP == 1 && LP_RTWORLD == 2 && LP_DYNLIGHT == 4 && MATERIALFLAG_FULLBRIGHT == 32 && SPR_OVERHEAD == 7 && SUPERCONTENTS_WATER == 2 && SUPERCONTENTS_SLIME == 4 && SUPERCONTENTS_LAVA == 8 && ENTMASK_ENGINE == 1 && ENTMASK_ENGINEVIEWMODELS == 2, "constants crates/xrs/src/clmain relies on");

#endif
