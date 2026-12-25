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
// xonotic-rs: crates/xrs/src/rmain2, what gl_rmain.c does once or a few times per frame, and choosing shader programs.
// Include after quakedef.h, r_shadow.h, xrs_material.h and xrs_rmain.h, only with XRS_RUST. Used by gl_rmain.c only.
// Each record has the engine variables and functions one module uses, in the same order as Env there.

#ifndef XRS_RMAIN2_H
#define XRS_RMAIN2_H

// In gl_rmain.c this and not XRS_RUST chooses between the C and the port. So the tests of other ports, which take
// slices of that file and don't include this, get the original functions around what they test.
#define XRS_RMAIN2

/// rmain2/program.rs
typedef struct xrs_program_env_s
{
	const xrs_material_env_t *material;
	struct r_glsl_permutation_s **current;
	struct r_glsl_permutation_s *(*hash)[256];
	memexpandablearray_t *records;
	void *(*allocrecord)(memexpandablearray_t *l);
	void (*announce)(unsigned int mode, uint64_t permutation);
	void (*compile)(struct r_glsl_permutation_s *p, unsigned int mode, uint64_t permutation);
	void *useprogram; ///< address of the function pointer
	const float *modelviewprojection;
	const float *modelview;
	const double *clienttime;
	const int *glslgamma2d;
	const qbool *srgb2d;
	const qbool *trivialgamma;
	const matrix4x4_t *viewmatrix;
}
xrs_program_env_t;

/// what motion blur remembers between frames
typedef struct xrs_blur_s
{
	float average;
	vec3_t oldangles; ///< to see how quickly the mouse is moving
}
xrs_blur_t;

/// rmain2/env.rs
typedef struct xrs_frame_env_s
{
	// the rest of the renderer's state
	const xrs_material_env_t *material;
	const xrs_program_env_t *program;
	r_refdef_view_t *view;
	r_refdef_viewcache_t *viewcache;
	r_framebufferstate_t *fb;
	const float *viewblend;
	const double *nearclip;
	const double *farclip;
	const float *lightmapintensity;
	const float *ambientintensity;
	const unsigned short *lightstylevalue;
	const qbool *envmap;
	const double *lastdrawscreentime;
	float *viewscalefps;
	xrs_blur_t *blur;
	// entities
	entity_render_t ***entities;
	const int *numentities;
	const msurface_t ***surfacelist;
	int *maxsurfacelist;
	// decals
	const double *scenetime;
	const unsigned int *decalsequence;
	const void *decalqueue;
	int *numqueueddecals;
	skinframe_t **decalskinframe;
	// the client and the screen
	const double *realtime;
	const double *time;
	const double *oldtime;
	const double *realframetime;
	float *motionbluralpha;
	const float *movement_velocity;
	const float *viewangles;
	const float *damage;
	const renderpath_t *renderpath;
	const int *modeheight;
	const int *samples;
	const unsigned int *maxtexturesize;
	const qbool *stencil;
	const float *screenvertex3f;
	const int *quad3i;
	const unsigned short *quad3s;
	// cvars
	cvar_t *r_hdr_irisadaptation;
	cvar_t *r_hdr_irisadaptation_multiplier;
	cvar_t *r_hdr_irisadaptation_minvalue;
	cvar_t *r_hdr_irisadaptation_maxvalue;
	cvar_t *r_hdr_irisadaptation_value;
	cvar_t *r_hdr_irisadaptation_fade_up;
	cvar_t *r_hdr_irisadaptation_fade_down;
	cvar_t *r_hdr_irisadaptation_radius;
	cvar_t *r_useinfinitefarclip;
	cvar_t *r_showsurfaces;
	cvar_t *r_speeds;
	cvar_t *r_lockvisibility;
	cvar_t *r_lockpvs;
	cvar_t *r_q1bsp_lightmap_updates_enabled;
	cvar_t *r_q1bsp_lightmap_updates_hidden_surfaces;
	cvar_t *r_q1bsp_lightmap_updates_combine;
	cvar_t *r_usedepthtextures;
	cvar_t *r_viewfbo;
	cvar_t *r_viewscale;
	cvar_t *r_viewscale_fpsscaling;
	cvar_t *r_viewscale_fpsscaling_target;
	cvar_t *r_viewscale_fpsscaling_multiply;
	cvar_t *r_viewscale_fpsscaling_stepmax;
	cvar_t *r_viewscale_fpsscaling_stepsize;
	cvar_t *r_viewscale_fpsscaling_min;
	cvar_t *r_bloom;
	cvar_t *r_bloom_resolution;
	cvar_t *r_bloom_blur;
	cvar_t *r_bloom_colorscale;
	cvar_t *r_bloom_colorexponent;
	cvar_t *r_bloom_brighten;
	cvar_t *r_bloom_colorsubtract;
	cvar_t *r_motionblur;
	cvar_t *r_damageblur;
	cvar_t *r_motionblur_velocityfactor;
	cvar_t *r_motionblur_velocityfactor_minspeed;
	cvar_t *r_motionblur_velocityfactor_maxspeed;
	cvar_t *r_motionblur_mousefactor;
	cvar_t *r_motionblur_mousefactor_minspeed;
	cvar_t *r_motionblur_mousefactor_maxspeed;
	cvar_t *r_motionblur_averaging;
	cvar_t *r_motionblur_minblur;
	cvar_t *r_motionblur_maxblur;
	cvar_t *r_motionblur_randomize;
	cvar_t *r_glsl_postprocess;
	cvar_t *r_glsl_saturation;
	cvar_t *r_fxaa;
	cvar_t *r_colorfringe;
	cvar_t *r_rendertarget_debug;
	cvar_t *r_water;
	cvar_t *r_water_clippingplanebias;
	cvar_t *r_water_resolutionmultiplier;
	cvar_t *r_water_lowquality;
	cvar_t *r_water_cameraentitiesonly;
	cvar_t *r_water_scissormode;
	cvar_t *r_water_hideplayer;
	cvar_t *chase_active;
	cvar_t *cl_decals_models;
	cvar_t *cl_decals_bias;
	cvar_t *cl_decals_newsystem_intensitymultiplier;
	cvar_t *cl_decals_max;
	cvar_t *cl_decals_time;
	cvar_t *cl_decals_fadetime;
	cvar_t *r_polygonoffset_decals_factor;
	cvar_t *r_polygonoffset_decals_offset;
	cvar_t *r_shadows;
	cvar_t *r_shadow_realtime_world;
	cvar_t *r_shadow_realtime_dlight;
	cvar_t *r_dynamic;
	cvar_t *r_drawparticles;
	cvar_t *r_drawdecals;
	// memory
	void *(*alloc)(size_t size);
	void *(*modelalloc)(model_t *model, size_t size);
	void (*free)(void *data);
	void (*setcvar)(cvar_t *var, float value);
	void *(*allocrecord)(memexpandablearray_t *l);
	void (*freerecord)(memexpandablearray_t *l, void *record);
	size_t (*indexrange)(const memexpandablearray_t *l);
	// entities and surfaces
	qbool (*animcache)(entity_render_t *ent, qbool wantnormals, qbool wanttangents);
	void (*drawnomodel)(entity_render_t *ent);
	void (*lightpoint)(float *ambient, float *diffuse, float *lightdir, const vec3_t p, const int flags, float lightmapintensity, float ambientintensity);
	void (*activate)(const entity_render_t *ent, qbool wantnormals, qbool wanttangents, qbool prepass);
	void (*drawdebugmodel)(void);
	void (*buildlightmap)(const entity_render_t *ent, msurface_t *surface, int combine);
	void (*queuesurfaces)(entity_render_t *ent, int numsurfaces, const msurface_t **surfacelist, int flagsmask, qbool writedepth, qbool depthonly, qbool prepass, qbool ui);
	// decals
	void (*resetdecals)(decalsystem_t *decalsystem);
	void (*expanddecals)(decalsystem_t *decalsystem);
	int (*trianglesforbox)(const bih_t *bih, int maxtriangles, int *trianglelist_idx, int *trianglelist_surf, const float *mins, const float *maxs);
	void (*decalentity)(entity_render_t *ent, int numdecals, int numtris);
	// views and render targets
	void (*ortho)(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float x1, float y1, float x2, float y2, float zNear, float zFar, const float *nearplane);
	void (*ortho3d)(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float frustumx, float frustumy, float nearclip, float farclip, const float *nearplane);
	void (*perspective)(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float frustumx, float frustumy, float zNear, float zFar, const float *nearplane);
	void (*infinite)(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float frustumx, float frustumy, float zNear, const float *nearplane);
	void (*setviewport)(const r_viewport_t *v);
	void (*settargets)(int fbo);
	void (*maketextures)(r_rendertarget_t *r, unsigned int number);
	rtexture_t *(*makeghost)(int width, int height, textype_t textype);
	void (*freetexture)(rtexture_t *t);
	void (*destroyfbo)(int fbo);
	void (*copytotexture)(rtexture_t *tex, int tx, int ty, int sx, int sy, int width, int height);
	void (*reset2d)(int viewfbo, rtexture_t *viewdepthtexture, rtexture_t *viewcolortexture, int viewx, int viewy, int viewwidth, int viewheight);
	void (*reset3d)(int viewfbo, rtexture_t *viewdepthtexture, rtexture_t *viewcolortexture, int viewx, int viewy, int viewwidth, int viewheight);
	void (*updateview)(const int *myscissor);
	void (*renderscene)(int viewfbo, rtexture_t *viewdepthtexture, rtexture_t *viewcolortexture, int viewx, int viewy, int viewwidth, int viewheight);
	qbool (*transformview)(int entnum, matrix4x4_t *viewmatrix, mplane_t *clipplane, vec3_t visorigin);
	void (*fatpvs)(const float *org, unsigned char **pvsbuffer, qbool merge);
	qbool (*scissorforbox)(const float *mins, const float *maxs, int *scissor);
	void (*watererror)(void);
	void (*uservecs)(float (*uservecs)[4]);
	qbool (*stereo)(void);
	qbool (*stereomasking)(void);
	// drawing
	void (*entitymatrix)(const matrix4x4_t *matrix);
	void (*clearscreen)(qbool fogcolor);
	void (*scissor)(int x, int y, int width, int height);
	void (*scissortest)(int state);
	void (*clear)(int mask, const float *colorvalue, float depthvalue, int stencilvalue);
	void (*color)(float cr, float cg, float cb, float ca);
	void (*arrays_generic)(int numvertices, const float *vertex3f, const float *color4f, const float *texcoord2f);
	void (*arrays_mesh)(int numvertices, const float *vertex3f, const float *svector3f, const float *tvector3f, const float *normal3f, const float *color4f, const float *texcoordtexture2f, const float *texcoordlightmap2f);
	void (*drawelements)(int firstvertex, int numvertices, int firsttriangle, int numtriangles, const int *element3i, const r_meshbuffer_t *element3i_indexbuffer, int element3i_bufferoffset, const unsigned short *element3s, const r_meshbuffer_t *element3s_indexbuffer, int element3s_bufferoffset);
}
xrs_frame_env_t;

// program.rs
void xrs_program_select(const xrs_program_env_t *env, unsigned int mode, uint64_t permutation);
void xrs_program_generic(const xrs_program_env_t *env, rtexture_t *t, qbool usegamma, qbool notrippy, qbool suppresstexalpha);
void xrs_program_depth(const xrs_program_env_t *env, qbool notrippy, qbool depthrgb, qbool skeletal);
void xrs_program_deferredlight(const xrs_program_env_t *env, const rtlight_t *rtlight);
// visit.rs
void xrs_frame_animcache(const xrs_frame_env_t *env);
qbool xrs_frame_sky(const xrs_frame_env_t *env);
void xrs_frame_draw(const xrs_frame_env_t *env);
void xrs_frame_depth(const xrs_frame_env_t *env);
void xrs_frame_debug(const xrs_frame_env_t *env);
void xrs_frame_waterplanes(const xrs_frame_env_t *env);
void xrs_frame_sort(const xrs_frame_env_t *env);
void xrs_frame_iris(const xrs_frame_env_t *env, const vec3_t point);
// surfaces.rs
void xrs_frame_modelsurfaces(const xrs_frame_env_t *env, entity_render_t *ent, qbool skysurfaces, qbool writedepth, qbool depthonly, qbool debug, qbool prepass, qbool ui);
// decals.rs
void xrs_frame_decals_splat(const xrs_frame_env_t *env);
void xrs_frame_decals_fade(const xrs_frame_env_t *env, entity_render_t *ent);
void xrs_frame_decals_draw(const xrs_frame_env_t *env, entity_render_t *ent);
// tables.rs
void xrs_table_normalcube(void *pixels);
void xrs_table_fog(float *table, const float *params, qbool exp2, void (*trace)(double distance, double left, double visible), void *pixels);
void xrs_table_fogheight(const void *layers, int size, void *table);
// view.rs
void xrs_frame_setupview(const xrs_frame_env_t *env, qbool allowwaterclippingplane, int fbo, int x, int y, int width, int height);
void xrs_frame_viewvectors(const xrs_frame_env_t *env);
void xrs_frame_resizeviewcache(const xrs_frame_env_t *env);
r_rendertarget_t *xrs_frame_target(const xrs_frame_env_t *env, int width, int height, int depthtextype, qbool depthisrenderbuffer, int color0, int color1, int color2, int color3);
void xrs_frame_freetargets(const xrs_frame_env_t *env, qbool force);
// post.rs
void xrs_frame_startbloom(const xrs_frame_env_t *env);
qbool xrs_frame_blendistrivial(const xrs_frame_env_t *env, int viewwidth, int viewheight, int width, int height);
void xrs_frame_motionblur(const xrs_frame_env_t *env, int fbo, rtexture_t *depthtexture, rtexture_t *colortexture, int x, int y, int width, int height);
void xrs_frame_blend(const xrs_frame_env_t *env, rtexture_t *viewcolortexture, int fbo, rtexture_t *depthtexture, rtexture_t *colortexture, int x, int y, int width, int height);
// water.rs
void xrs_frame_startwater(const xrs_frame_env_t *env, int viewwidth, int viewheight);
void xrs_frame_waterplanepvs(const xrs_frame_env_t *env, r_waterstate_waterplane_t *plane, const vec3_t center);
void xrs_frame_waterplanetextures(const xrs_frame_env_t *env, int fbo, rtexture_t *depthtexture, rtexture_t *colortexture, int x, int y, int width, int height);

#define XRS_RMAIN2_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/rmain2 relies on")
XRS_RMAIN2_LAYOUT(sizeof(xrs_program_env_t) == 15 * 8);
XRS_RMAIN2_LAYOUT(offsetof(rtlight_t, currentcolor) == 288 && offsetof(rtlight_t, currentcubemap) == 312);
_Static_assert(SHADERMODE_DEPTH_OR_SHADOW == 2 && SHADERMODE_DEFERREDLIGHTSOURCE == 16 && SHADERMODE_COUNT == 17 && SHADERPERMUTATION_COUNT == 32, "rmain2/program.rs has these");
_Static_assert(SHADERPERMUTATION_VIEWTINT == (1u << 2) && SHADERPERMUTATION_GAMMARAMPS == (1u << 9), "rmain2/program.rs has these");

XRS_RMAIN2_LAYOUT(sizeof(xrs_frame_env_t) == 160 * 8);
XRS_RMAIN2_LAYOUT(sizeof(r_refdef_view_t) == 724 && offsetof(r_refdef_view_t, colormask) == 688 && offsetof(r_refdef_view_t, clear) == 708 && offsetof(r_refdef_view_t, isoverlay) == 709 && offsetof(r_refdef_view_t, ismain) == 710 && offsetof(r_refdef_view_t, showdebug) == 711);
XRS_RMAIN2_LAYOUT(offsetof(r_refdef_view_t, cullface_front) == 712 && offsetof(r_refdef_view_t, cullface_back) == 716 && offsetof(r_refdef_view_t, usecustompvs) == 337 && offsetof(r_refdef_view_t, usevieworiginculling) == 424);
XRS_RMAIN2_LAYOUT(sizeof(r_refdef_viewcache_t) == 56 && offsetof(r_refdef_viewcache_t, world_numsurfaces) == 8 && offsetof(r_refdef_viewcache_t, entityvisible) == 16 && offsetof(r_refdef_viewcache_t, world_pvsbits) == 24);
XRS_RMAIN2_LAYOUT(offsetof(r_refdef_viewcache_t, world_leafvisible) == 32 && offsetof(r_refdef_viewcache_t, world_surfacevisible) == 40);
XRS_RMAIN2_LAYOUT(sizeof(r_rendertarget_t) == 120 && offsetof(r_rendertarget_t, texturewidth) == 32 && offsetof(r_rendertarget_t, colortextype) == 40 && offsetof(r_rendertarget_t, depthtextype) == 56 && offsetof(r_rendertarget_t, depthisrenderbuffer) == 60);
XRS_RMAIN2_LAYOUT(offsetof(r_rendertarget_t, fbo) == 64 && offsetof(r_rendertarget_t, colortexture) == 72 && offsetof(r_rendertarget_t, depthtexture) == 104 && offsetof(r_rendertarget_t, lastusetime) == 112);
XRS_RMAIN2_LAYOUT(offsetof(r_framebufferstate_t, textype) == 0 && offsetof(r_framebufferstate_t, screentexturewidth) == 4 && offsetof(r_framebufferstate_t, rt_screen) == 16 && offsetof(r_framebufferstate_t, rt_bloom) == 24 && offsetof(r_framebufferstate_t, ghosttexture) == 32);
XRS_RMAIN2_LAYOUT(offsetof(r_framebufferstate_t, ghosttexcoord2f) == 40 && offsetof(r_framebufferstate_t, bloomwidth) == 72 && offsetof(r_framebufferstate_t, offsettexcoord2f) == 80 && offsetof(r_framebufferstate_t, water) == 112);
XRS_RMAIN2_LAYOUT(offsetof(r_framebufferstate_t, ghosttexture_valid) == 1704 && offsetof(r_framebufferstate_t, usedepthtextures) == 1705 && offsetof(r_framebufferstate_t, rendertargets) == 1712);
_Static_assert(sizeof(textype_t) == 4 && TEXTYPE_UNUSED == 0 && TEXTYPE_COLORBUFFER == 17 && TEXTYPE_COLORBUFFER16F == 18 && TEXTYPE_COLORBUFFER32F == 19 && TEXTYPE_DEPTHBUFFER24STENCIL8 == 22, "rmain2/env.rs has these");
_Static_assert(r_stat_entities == 3 && r_stat_entities_surfaces == 4 && r_stat_entities_triangles == 5 && r_stat_drawndecals == 13 && r_stat_bloom == 33 && r_stat_bloom_copypixels == 34 && r_stat_bloom_drawpixels == 35 && r_stat_rendertargets_used == 36 && r_stat_rendertargets_pixels == 37, "rmain2/env.rs has these");
_Static_assert(SHADERMODE_POSTPROCESS == 1 && SHADERPERMUTATION_SATURATION == (1u << 4) && SHADERPERMUTATION_BLOOM == (1u << 12) && SHADERPERMUTATION_POSTPROCESSING == (1u << 14), "rmain2/post.rs has these");
_Static_assert(GL_FRONT == 0x404 && GL_BACK == 0x405 && GL_COLOR_BUFFER_BIT == 0x4000 && RENDERPATH_GL32 == 0 && LP_LIGHTMAP + LP_RTWORLD + LP_DYNLIGHT == 7, "crates/xrs/src/rmain2 has these");
_Static_assert(Q3SURFACEFLAG_NOMARKS == 32, "rmain2/decals.rs has this");
_Static_assert(offsetof(r_refdef_t, fogmasktable_density) == offsetof(r_refdef_t, fogmasktable_start) + 12 && offsetof(r_refdef_t, fogmasktable_alpha) == offsetof(r_refdef_t, fogmasktable_start) + 4, "xrs_table_fog takes these four together");

#endif
