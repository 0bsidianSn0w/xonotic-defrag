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
// xonotic-rs: crates/xrs/src/material, the CPU work done for every batch of surfaces.
// Include after quakedef.h and r_shadow.h, only with XRS_RUST. Used by gl_rmain.c only.

#ifndef XRS_MATERIAL_H
#define XRS_MATERIAL_H

struct xrs_rsurf_env_s;
struct r_glsl_permutation_s;

// GLES2 headers don't define it
#ifndef GLAPIENTRY
#define GLAPIENTRY
#endif

/// The engine variables and functions the Rust side uses: Env in material/env.rs, in the same order.
typedef struct xrs_material_env_s
{
	// the surface being rendered
	rsurfacestate_t *rsurface;
	const struct xrs_rsurf_env_s *rsurf_env;
	struct r_glsl_permutation_s *const *permutation;
	int *stats;
	const int *textureframe;
	const entity_render_t *ui_entity;
	// the view and the world
	const float *colorscale;
	const qbool *isoverlay;
	const qbool *showdebug;
	const int *cullface_back;
	const float *quality;
	const float *view_origin;
	const float *view_forward;
	const float *screentodepth;
	const double *time;
	model_t *const *worldmodel;
	entity_render_t *const *worldentity;
	const float *polygonfactor;
	const float *polygonoffset;
	const qbool *drawworld;
	const protocolversion_t *protocol;
	const qbool *allowalphatocoverage;
	float *fog;
	qbool *fogenabled;
	int *fogheight;
	r_waterstate_t *water;
	const int *screentexturesize;
	const matrix4x4_t *waterscrollmatrix;
	// shadow maps, deferred lighting and the bounce grid
	const qbool *usingshadowmap2d;
	const qbool *usingshadowmaportho;
	const qbool *shadowmapvsdct;
	const qbool *usingdeferredprepass;
	const matrix4x4_t *shadowmapmatrix;
	const float *modelshadowmap_texturescale;
	const float *modelshadowmap_parameters;
	const float *lightshadowmap_texturescale;
	const float *lightshadowmap_parameters;
	rtexture_t *const *bouncegrid_texture;
	const qbool *bouncegrid_directional;
	const matrix4x4_t *bouncegrid_matrix;
	const float *bouncegrid_intensity;
	// engine textures
	rtexture_t *const *r_texture_white;
	rtexture_t *const *r_texture_black;
	rtexture_t *const *r_texture_grey128;
	rtexture_t *const *r_texture_notexture;
	rtexture_t *const *r_texture_blanknormalmap;
	rtexture_t *const *r_texture_whitecube;
	rtexture_t *const *r_texture_gammaramps;
	rtexture_t *const *r_texture_fogattenuation;
	rtexture_t *const *r_texture_fogheighttexture;
	rtexture_t *const *r_shadow_attenuationgradienttexture;
	rtexture_t *const *r_shadow_prepassgeometrynormalmaptexture;
	rtexture_t *const *r_shadow_prepasslightingdiffusetexture;
	rtexture_t *const *r_shadow_prepasslightingspeculartexture;
	rtexture_t *const *r_shadow_shadowmap2ddepthbuffer;
	rtexture_t *const *r_shadow_shadowmap2ddepthtexture;
	rtexture_t *const *r_shadow_shadowmapvsdcttexture;
	// cvars (.integer or .value)
	const int *r_trippy;
	const int *r_water;
	const int *r_novis;
	const int *gl_lightmaps;
	const int *r_showsurfaces;
	const int *r_transparent_alphatocoverage;
	const int *r_transparentdepthmasking;
	const int *r_transparent_sortsurfacesbynearest;
	const int *r_shadow_gloss;
	const int *r_shadow_glossexact;
	const int *r_glsl_deluxemapping;
	const int *r_glsl_offsetmapping;
	const int *r_glsl_offsetmapping_reliefmapping;
	const int *r_glsl_offsetmapping_steps;
	const int *r_glsl_offsetmapping_reliefmapping_steps;
	const int *r_glsl_offsetmapping_reliefmapping_refinesteps;
	const int *r_glsl_offsetmapping_lod_distance;
	const int *r_smoothnormals_areaweighting;
	const int *r_fullbright;
	const int *r_fullbright_directed;
	const int *r_drawfog;
	const int *r_fog_exp2;
	const float *r_wateralpha;
	const float *r_water_refractdistort;
	const float *r_water_reflectdistort;
	const float *r_hdr_glowintensity;
	const float *r_glsl_offsetmapping_scale;
	const float *r_shadow_glossexponent;
	const float *r_shadow_glossintensity;
	const float *r_shadow_gloss2intensity;
	const float *r_shadow_gloss2exponent;
	const float *r_polygonoffset_submodel_factor;
	const float *r_polygonoffset_submodel_offset;
	const qbool *gpuskeletal;
	// OpenGL (addresses of the function pointers, which are looked up when the context is created)
	void (GLAPIENTRY **uniform1f)(GLint, GLfloat);
	void (GLAPIENTRY **uniform2f)(GLint, GLfloat, GLfloat);
	void (GLAPIENTRY **uniform3f)(GLint, GLfloat, GLfloat, GLfloat);
	void (GLAPIENTRY **uniform4f)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
	void (GLAPIENTRY **uniformMatrix3fv)(GLint, GLsizei, GLboolean, const GLfloat *);
	void (GLAPIENTRY **uniformMatrix4fv)(GLint, GLsizei, GLboolean, const GLfloat *);
	// the engine's GL state, which skips what is already set
	void (*blendfunc)(int src, int dst);
	void (*alphatocoverage)(qbool state);
	void (*depthmask)(int state);
	void (*depthtest)(int state);
	void (*depthrange)(float nearfrac, float farfrac);
	void (*polygonoffset_set)(float planeoffset, float depthoffset);
	void (*cullface)(int state);
	void (*texbind)(unsigned int unitnum, rtexture_t *tex);
	int (*textureflags)(rtexture_t *rt);
	void (*bindskeleton)(void);
	void (*setpermutation)(unsigned int mode, uint64_t permutation);
	void (*setupdepth)(qbool notrippy, qbool depthrgb, qbool skeletal);
	// batches and entities
	void (*prepare)(rsurfacestate_t *rs, const struct xrs_rsurf_env_s *env, int batchneed, int numsurfaces, const msurface_t **list);
	void (*uploadbuffers)(void);
	void (*prepare_vertex3f)(int numvertices, const float *vertex3f, const r_meshbuffer_t *vertexbuffer, int bufferoffset);
	void (*drawbatch)(void);
	void (*drawsky)(int texturenumsurfaces, const msurface_t **texturesurfacelist);
	void (*drawshowsurfaces)(int texturenumsurfaces, const msurface_t **texturesurfacelist, qbool writedepth);
	void (*addtransparent)(dptransparentsortcategory_t category, const float *center, int surfacenumber);
	void (*framedata_mark)(void);
	void (*framedata_return)(void);
	void *(*framedata_alloc)(size_t size);
	r_meshbuffer_t *(*uniformdata_store)(size_t datasize, const void *data, int *returnbufferoffset);
	void (*buildtransforms)(const model_t *model, const frameblend_t *frameblend, const skeleton_t *skeleton, float *bonepose, float *boneposerelative);
	void (*entitymatrix)(const matrix4x4_t *matrix);
	int (*qwskin_index)(const entity_render_t *ent);
	skinframe_t *(*qwskin_frame)(int i);
	void (*generatetextures)(skinframe_t *skinframe, qbool colormapped);
	void (*buildnormals)(int firstvertex, int numvertices, int numtriangles, const float *vertex3f, const int *elements, float *normal3f, qbool areaweighting);
	void (*buildvectors)(int firstvertex, int numvertices, int numtriangles, const float *vertex3f, const float *texcoord2f, const float *normal3f, const int *elements, float *svector3f, float *tvector3f, qbool areaweighting);
	void (*fogheighttexture)(void);
	void (*fogtexture)(void);
}
xrs_material_env_t;

/// the geometry given to RSurf_ActiveCustomEntity: CustomEntity in material/entity.rs
typedef struct xrs_customentity_s
{
	const matrix4x4_t *matrix, *inversematrix;
	double shadertime;
	float color[4];
	const float *vertex3f, *texcoord2f, *normal3f, *svector3f, *tvector3f, *color4f;
	const int *element3i;
	const unsigned short *element3s;
	int entflags, numvertices, numtriangles;
	qbool wantnormals, wanttangents;
}
xrs_customentity_t;

/// what R_UpdateVariables sets from cvars and the world: SceneVars in material/frame.rs
typedef struct xrs_scenevars_s
{
	// results
	double farclip, nearclip;
	float ambientintensity, lightmapintensity;
	qbool rtworld, rtworldshadows, rtdlight, rtdlightshadows, gpuskeletal;
	qbool world, q3bsp, stencil, gl32;
	// cvars
	float ambient, farclip_base, farclip_world, nearclip_cvar, rtworld_lightmaps;
	int rtworld_cvar, rtworldshadows_cvar, rtdlight_cvar, rtdlightshadows_cvar, flashblend, dynamic, showsurfaces, skeletal;
	// the world's
	float radius, lightmapscale, stylevalue;
}
xrs_scenevars_t;

/// the size of Cache in material/uniforms.rs, in 64 bit words
#define XRS_MATERIAL_CACHE_WORDS 246

texture_t *xrs_material_update_texture(const xrs_material_env_t *env, texture_t *t);
void xrs_material_program(struct r_glsl_permutation_s *p);
void xrs_material_uniform(const xrs_material_env_t *env, const int *location, int count, const float *v);
void xrs_material_setup_surface(const xrs_material_env_t *env, const float *ambient, const float *diffuse, const float *specular, int pass, int count, const msurface_t **list, const r_waterstate_waterplane_t *waterplane, qbool notrippy, qbool ui);
void xrs_material_activate_model(const xrs_material_env_t *env, const entity_render_t *ent, qbool wantnormals, qbool wanttangents, qbool prepass);
void xrs_material_activate_custom(const xrs_material_env_t *env, const xrs_customentity_t *c);
qbool xrs_material_animcache(const xrs_material_env_t *env, entity_render_t *ent, qbool wantnormals, qbool wanttangents);
r_waterstate_waterplane_t *xrs_material_add_waterplane(const xrs_material_env_t *env, const msurface_t *surface, float *center);
void xrs_material_depth_and_culling(const xrs_material_env_t *env, qbool ui);
void xrs_material_draw_list(const xrs_material_env_t *env, int count, const msurface_t **list, qbool writedepth, qbool prepass, qbool ui);
void xrs_material_queue(const xrs_material_env_t *env, int count, const msurface_t **list, int flagsmask, qbool writedepth, qbool depthonly, qbool prepass, qbool ui);
qbool xrs_material_sorted_positions(const int *sorted, int start, int n, int *pos);
int xrs_material_visible_surfaces(const msurface_t *surfaces, const unsigned char *visible, const int *sorted, const int *sortedpos, int n, uint64_t *bits, const msurface_t **list);
int xrs_material_surfaces(const msurface_t *surfaces, const int *sorted, const unsigned char *visible, int start, int end, const msurface_t **list);
void xrs_material_dirty_lightmaps(model_brush_lightstyleinfo_t *styles, int count, const unsigned short *values, unsigned char *update);
void xrs_material_update_fog(const xrs_material_env_t *env);
void xrs_material_scenevars(xrs_scenevars_t *vars);
void xrs_material_gammaramps(const unsigned short *ramp, size_t n, unsigned char *bgra);

// what the Rust side mirrors (material/env.rs, sys.rs, rsurf/state.rs)
#define XRS_MATERIAL_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/material relies on")
XRS_MATERIAL_LAYOUT(sizeof(xrs_material_env_t) == 129 * 8);
XRS_MATERIAL_LAYOUT(sizeof(xrs_customentity_t) == 120 && offsetof(xrs_customentity_t, color) == 24 && offsetof(xrs_customentity_t, element3s) == 96 && offsetof(xrs_customentity_t, wanttangents) == 117);
XRS_MATERIAL_LAYOUT(sizeof(xrs_scenevars_t) == 104 && offsetof(xrs_scenevars_t, ambient) == 36 && offsetof(xrs_scenevars_t, rtworld_cvar) == 56 && offsetof(xrs_scenevars_t, stylevalue) == 96);
XRS_MATERIAL_LAYOUT(sizeof(rsurfacestate_t) == 1200 && offsetof(rsurfacestate_t, entity) == 1192 && offsetof(rsurfacestate_t, ent_skinnum) == 640 && offsetof(rsurfacestate_t, ent_alttextures) == 652 && offsetof(rsurfacestate_t, matrixscale) == 792);
XRS_MATERIAL_LAYOUT(offsetof(rsurfacestate_t, frameblend) == 800 && offsetof(rsurfacestate_t, skeleton) == 864 && offsetof(rsurfacestate_t, basepolygonfactor) == 884 && offsetof(rsurfacestate_t, uselightmaptexture) == 920 && offsetof(rsurfacestate_t, fograngerecip) == 924);
XRS_MATERIAL_LAYOUT(offsetof(rsurfacestate_t, rtlight) == 960 && offsetof(rsurfacestate_t, entitylightorigin) == 968 && offsetof(rsurfacestate_t, entitytolight) == 980);
XRS_MATERIAL_LAYOUT(sizeof(texture_t) == 1096 && offsetof(texture_t, basematerialflags) == 72 && offsetof(texture_t, currentmaterialflags) == 76 && offsetof(texture_t, basealpha) == 80);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, biaspolygonfactor) == 84 && offsetof(texture_t, biaspolygonoffset) == 88 && offsetof(texture_t, currentskinframe) == 96 && offsetof(texture_t, backgroundcurrentskinframe) == 104);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, anim_total) == 112 && offsetof(texture_t, anim_frames) == 120 && offsetof(texture_t, animated) == 280 && offsetof(texture_t, update_lastrenderframe) == 284);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, update_lastrenderentity) == 288 && offsetof(texture_t, currentalpha) == 296 && offsetof(texture_t, currentblendfunc) == 300 && offsetof(texture_t, currentframe) == 312);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, currenttexmatrix) == 320 && offsetof(texture_t, currentbackgroundtexmatrix) == 384 && offsetof(texture_t, materialshaderpass) == 656 && offsetof(texture_t, backgroundshaderpass) == 664);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, colormapping) == 676 && offsetof(texture_t, basetexture) == 680 && offsetof(texture_t, nmaptexture) == 704 && offsetof(texture_t, reflectcubetexture) == 744);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, backgroundbasetexture) == 752 && offsetof(texture_t, backgroundglowtexture) == 776 && offsetof(texture_t, specularpower) == 784 && offsetof(texture_t, render_glowmod) == 788);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, render_modellight_lightdir_world) == 824 && offsetof(texture_t, render_rtlight_specular) == 908 && offsetof(texture_t, render_colormap_shirt) == 932);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, customblendfunc) == 944 && offsetof(texture_t, reflectmin) == 984 && offsetof(texture_t, refractfactor) == 992 && offsetof(texture_t, refractcolor4f) == 996);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, reflectcolor4f) == 1016 && offsetof(texture_t, r_water_wateralpha) == 1032 && offsetof(texture_t, r_water_waterscroll) == 1036 && offsetof(texture_t, camera_entity) == 1048);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, offsetmapping) == 1052 && offsetof(texture_t, offsetscale) == 1056 && offsetof(texture_t, offsetbias) == 1060 && offsetof(texture_t, transparentsort) == 1064);
XRS_MATERIAL_LAYOUT(offsetof(texture_t, specularscalemod) == 1068 && offsetof(texture_t, specularpowermod) == 1072);
XRS_MATERIAL_LAYOUT(sizeof(texture_shaderpass_t) == 1016 && offsetof(texture_shaderpass_t, framerate) == 4 && offsetof(texture_shaderpass_t, numframes) == 8 && offsetof(texture_shaderpass_t, skinframes) == 16);
XRS_MATERIAL_LAYOUT(offsetof(texture_shaderpass_t, tcmods) == 628);
XRS_MATERIAL_LAYOUT(sizeof(skinframe_t) == 280 && offsetof(skinframe_t, merged) == 8 && offsetof(skinframe_t, base) == 16 && offsetof(skinframe_t, pants) == 24 && offsetof(skinframe_t, shirt) == 32);
XRS_MATERIAL_LAYOUT(offsetof(skinframe_t, nmap) == 40 && offsetof(skinframe_t, gloss) == 48 && offsetof(skinframe_t, glow) == 56 && offsetof(skinframe_t, fog) == 64 && offsetof(skinframe_t, reflect) == 72);
XRS_MATERIAL_LAYOUT(offsetof(skinframe_t, qpixels) == 256);
XRS_MATERIAL_LAYOUT(sizeof(msurface_t) == 96 && offsetof(msurface_t, num_triangles) == 0 && offsetof(msurface_t, num_firsttriangle) == 4 && offsetof(msurface_t, num_vertices) == 8);
XRS_MATERIAL_LAYOUT(offsetof(msurface_t, num_firstvertex) == 12 && offsetof(msurface_t, texture) == 16 && offsetof(msurface_t, lightmaptexture) == 24 && offsetof(msurface_t, deluxemaptexture) == 32);
XRS_MATERIAL_LAYOUT(offsetof(msurface_t, mins) == 40 && offsetof(msurface_t, maxs) == 52);
XRS_MATERIAL_LAYOUT(sizeof(entity_render_t) == 808 && offsetof(entity_render_t, matrix) == 0 && offsetof(entity_render_t, inversematrix) == 64 && offsetof(entity_render_t, alpha) == 128);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, transparent_offset) == 136 && offsetof(entity_render_t, model) == 144 && offsetof(entity_render_t, entitynumber) == 152 && offsetof(entity_render_t, colormap_pantscolor) == 156);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, colormap_shirtcolor) == 168 && offsetof(entity_render_t, skinnum) == 188 && offsetof(entity_render_t, flags) == 192 && offsetof(entity_render_t, glowmod) == 208);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, framegroupblend) == 224 && offsetof(entity_render_t, shadertime) == 288 && offsetof(entity_render_t, frameblend) == 320 && offsetof(entity_render_t, skeleton) == 384);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, animcache_vertex3f) == 392 && offsetof(entity_render_t, animcache_normal3f) == 416 && offsetof(entity_render_t, animcache_svector3f) == 440);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, animcache_tvector3f) == 464 && offsetof(entity_render_t, animcache_skeletaltransform3x4) == 488 && offsetof(entity_render_t, animcache_skeletaltransform3x4buffer) == 496);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, animcache_skeletaltransform3x4offset) == 504 && offsetof(entity_render_t, animcache_skeletaltransform3x4size) == 508 && offsetof(entity_render_t, render_fullbright) == 560);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, render_glowmod) == 572 && offsetof(entity_render_t, render_modellight_ambient) == 584 && offsetof(entity_render_t, render_modellight_lightdir_world) == 608);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, render_lightmap_ambient) == 644 && offsetof(entity_render_t, render_rtlight_diffuse) == 680 && offsetof(entity_render_t, render_rtlight_specular) == 692);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, render_modellight_forced) == 704 && offsetof(entity_render_t, render_rtlight_disabled) == 705 && offsetof(entity_render_t, render_lightgrid) == 706);
XRS_MATERIAL_LAYOUT(offsetof(entity_render_t, userwavefunc_param) == 792);
XRS_MATERIAL_LAYOUT(sizeof(model_t) == 3272 && offsetof(model_t, numskins) == 168 && offsetof(model_t, skinscenes) == 256 && offsetof(model_t, submodelsurfaces_start) == 272 && offsetof(model_t, submodelsurfaces_end) == 276);
XRS_MATERIAL_LAYOUT(offsetof(model_t, modelsurfaces_sorted) == 280 && offsetof(model_t, modelsurfaces_sortedpos) == 288 && offsetof(model_t, num_bones) == 504 && offsetof(model_t, num_surfaces) == 580);
XRS_MATERIAL_LAYOUT(offsetof(model_t, data_surfaces) == 592 && offsetof(model_t, surfmesh) == 608 && offsetof(model_t, AnimateVertices) == 1016 && offsetof(model_t, Draw) == 1040 && offsetof(model_t, brush.submodel) == 1192);
XRS_MATERIAL_LAYOUT(offsetof(model_t, brush.supportwateralpha) == 1688 && offsetof(model_t, brushq1.num_lightstyles) == 2856 && offsetof(model_t, brushq1.data_lightstyleinfo) == 2864);
XRS_MATERIAL_LAYOUT(offsetof(model_t, brushq1.lightmapupdateflags) == 2872 && offsetof(model_t, brushq3.lightgridworldtotexturematrix) == 3176 && offsetof(model_t, brushq3.lightgridtexture) == 3240);
XRS_MATERIAL_LAYOUT(offsetof(model_t, brushq3.deluxemapping) == 3248 && offsetof(model_t, brushq3.deluxemapping_modelspace) == 3249 && offsetof(model_t, lit) == 3260);
XRS_MATERIAL_LAYOUT(sizeof(surfmesh_t) == 400 && offsetof(surfmesh_t, num_triangles) == 0 && offsetof(surfmesh_t, data_element3i) == 8 && offsetof(surfmesh_t, num_vertices) == 16 && offsetof(surfmesh_t, data_vertex3f) == 24);
XRS_MATERIAL_LAYOUT(offsetof(surfmesh_t, data_lightmapcolor4f) == 72 && offsetof(surfmesh_t, data_skeletalindex4ub) == 80 && offsetof(surfmesh_t, data_lightmapoffsets) == 96);
XRS_MATERIAL_LAYOUT(offsetof(surfmesh_t, data_element3i_indexbuffer) == 104 && offsetof(surfmesh_t, data_element3s) == 120 && offsetof(surfmesh_t, data_element3s_bufferoffset) == 136);
XRS_MATERIAL_LAYOUT(offsetof(surfmesh_t, data_vertex3f_vertexbuffer) == 144 && offsetof(surfmesh_t, data_normal3f_bufferoffset) == 200 && offsetof(surfmesh_t, data_texcoordtexture2f_vertexbuffer) == 208);
XRS_MATERIAL_LAYOUT(offsetof(surfmesh_t, data_lightmapcolor4f_vertexbuffer) == 240 && offsetof(surfmesh_t, data_skeletalweight4ub_bufferoffset) == 280 && offsetof(surfmesh_t, isanimated) == 368);
XRS_MATERIAL_LAYOUT(sizeof(animscene_t) == 48 && offsetof(animscene_t, firstframe) == 32 && offsetof(animscene_t, framecount) == 36 && offsetof(animscene_t, framerate) == 44);
XRS_MATERIAL_LAYOUT(sizeof(skeleton_t) == 16 && offsetof(skeleton_t, relativetransforms) == 8);
XRS_MATERIAL_LAYOUT(sizeof(framegroupblend_t) == 16 && offsetof(framegroupblend_t, frame) == 0);
XRS_MATERIAL_LAYOUT(sizeof(rtlight_t) == 720 && offsetof(rtlight_t, currentcubemap) == 312);
XRS_MATERIAL_LAYOUT(sizeof(model_brush_lightstyleinfo_t) == 24 && offsetof(model_brush_lightstyleinfo_t, style) == 0 && offsetof(model_brush_lightstyleinfo_t, value) == 4);
XRS_MATERIAL_LAYOUT(offsetof(model_brush_lightstyleinfo_t, numsurfaces) == 8 && offsetof(model_brush_lightstyleinfo_t, surfacelist) == 16);
XRS_MATERIAL_LAYOUT(sizeof(r_waterstate_waterplane_t) == 96 && offsetof(r_waterstate_waterplane_t, rt_refraction) == 0 && offsetof(r_waterstate_waterplane_t, rt_reflection) == 8);
XRS_MATERIAL_LAYOUT(offsetof(r_waterstate_waterplane_t, rt_camera) == 16 && offsetof(r_waterstate_waterplane_t, plane) == 24 && offsetof(r_waterstate_waterplane_t, materialflags) == 48);
XRS_MATERIAL_LAYOUT(offsetof(r_waterstate_waterplane_t, pvsbits) == 56 && offsetof(r_waterstate_waterplane_t, pvsvalid) == 64 && offsetof(r_waterstate_waterplane_t, camera_entity) == 68);
XRS_MATERIAL_LAYOUT(offsetof(r_waterstate_waterplane_t, mins) == 72 && offsetof(r_waterstate_waterplane_t, maxs) == 84);
XRS_MATERIAL_LAYOUT(sizeof(r_waterstate_t) == 1592 && offsetof(r_waterstate_t, maxwaterplanes) == 24 && offsetof(r_waterstate_t, numwaterplanes) == 28 && offsetof(r_waterstate_t, waterplanes) == 32);
XRS_MATERIAL_LAYOUT(offsetof(r_waterstate_t, screenscale) == 1568 && offsetof(r_waterstate_t, screencenter) == 1576 && offsetof(r_waterstate_t, enabled) == 1584 && offsetof(r_waterstate_t, renderingscene) == 1585);
XRS_MATERIAL_LAYOUT(sizeof(r_rendertarget_t) == 120 && offsetof(r_rendertarget_t, colortexture) == 72);
XRS_MATERIAL_LAYOUT(sizeof(q3shaderinfo_layer_tcmod_t) == 48 && offsetof(q3shaderinfo_layer_tcmod_t, tcmod) == 0);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fogplaneviewdist) - offsetof(r_refdef_t, fogplane) == 16 && offsetof(r_refdef_t, fogplaneviewabove) - offsetof(r_refdef_t, fogplane) == 20);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fogheightfade) - offsetof(r_refdef_t, fogplane) == 24 && offsetof(r_refdef_t, fogcolor) - offsetof(r_refdef_t, fogplane) == 28 && offsetof(r_refdef_t, fogrange) - offsetof(r_refdef_t, fogplane) == 40);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fograngerecip) - offsetof(r_refdef_t, fogplane) == 44 && offsetof(r_refdef_t, fogmasktabledistmultiplier) - offsetof(r_refdef_t, fogplane) == 48);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fogmasktable) - offsetof(r_refdef_t, fogplane) == 52 && offsetof(r_refdef_t, fogmasktable_start) - offsetof(r_refdef_t, fogplane) == 4148);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fogmasktable_alpha) - offsetof(r_refdef_t, fogplane) == 4152 && offsetof(r_refdef_t, fogmasktable_range) - offsetof(r_refdef_t, fogplane) == 4156);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fogmasktable_density) - offsetof(r_refdef_t, fogplane) == 4160 && offsetof(r_refdef_t, fog_density) - offsetof(r_refdef_t, fogplane) == 4164);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fog_red) - offsetof(r_refdef_t, fogplane) == 4168 && offsetof(r_refdef_t, fog_green) - offsetof(r_refdef_t, fogplane) == 4172 && offsetof(r_refdef_t, fog_blue) - offsetof(r_refdef_t, fogplane) == 4176);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fog_alpha) - offsetof(r_refdef_t, fogplane) == 4180 && offsetof(r_refdef_t, fog_start) - offsetof(r_refdef_t, fogplane) == 4184 && offsetof(r_refdef_t, fog_end) - offsetof(r_refdef_t, fogplane) == 4188);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fog_height) - offsetof(r_refdef_t, fogplane) == 4192 && offsetof(r_refdef_t, fog_fadedepth) - offsetof(r_refdef_t, fogplane) == 4196);
XRS_MATERIAL_LAYOUT(offsetof(r_refdef_t, fog_height_tablescale) - offsetof(r_refdef_t, fog_height_tablesize) == 4 && offsetof(r_refdef_t, fog_height_texcoordscale) - offsetof(r_refdef_t, fog_height_tablesize) == 8);
_Static_assert(MATERIALFLAG_ALPHA == 0x2 && MATERIALFLAG_ADD == 0x4 && MATERIALFLAG_NODEPTHTEST == 0x8 && MATERIALFLAG_WATERALPHA == 0x10 && MATERIALFLAG_FULLBRIGHT == 0x20 && MATERIALFLAG_WALL == 0x40, "material/env.rs has these");
_Static_assert(MATERIALFLAG_SKY == 0x80 && MATERIALFLAG_WATERSCROLL == 0x100 && MATERIALFLAG_NODRAW == 0x200 && MATERIALFLAG_ALPHATEST == 0x800 && MATERIALFLAG_BLENDED == 0x1000 && MATERIALFLAG_CUSTOMBLEND == 0x2000, "material/env.rs has these");
_Static_assert(MATERIALFLAG_NOSHADOW == 0x4000 && MATERIALFLAG_VERTEXTEXTUREBLEND == 0x8000 && MATERIALFLAG_NOCULLFACE == 0x10000 && MATERIALFLAG_SHORTDEPTHRANGE == 0x20000 && MATERIALFLAG_WATERSHADER == 0x40000, "material/env.rs has these");
_Static_assert(MATERIALFLAG_REFRACTION == 0x80000 && MATERIALFLAG_REFLECTION == 0x100000 && MATERIALFLAG_MODELLIGHT == 0x200000 && MATERIALFLAG_CUSTOMSURFACE == 0x800000 && MATERIALFLAG_TRANSDEPTH == 0x1000000, "material/env.rs has these");
_Static_assert(MATERIALFLAG_CAMERA == 0x2000000 && MATERIALFLAG_NORTLIGHT == 0x4000000 && MATERIALFLAG_ALPHAGEN_VERTEX == 0x8000000 && MATERIALFLAG_OCCLUDE == 0x10000000 && MATERIALFLAG_VERTEXCOLOR == 0x20000000, "material/env.rs has these");
_Static_assert(MATERIALFLAG_LIGHTGRID == 0x40000000, "material/env.rs has these");
_Static_assert(MATERIALFLAGMASK_DEPTHSORTED == (MATERIALFLAG_BLENDED | MATERIALFLAG_NODEPTHTEST), "material/env.rs has these");
_Static_assert(RENDER_VIEWMODEL == 4 && RENDER_WORLDOBJECT == 64 && RENDER_CUSTOMIZEDMODELLIGHT == 4096 && RENDER_LIGHT == 131072 && RENDER_NOSELFSHADOW == 262144 && RENDER_NODEPTHTEST == 1048576, "material/env.rs has these");
_Static_assert(RENDER_ADDITIVE == 2097152 && RENDER_DOUBLESIDED == 4194304 && RENDER_DYNAMICMODELLIGHT == 8388608, "material/env.rs has these");
_Static_assert(GL_NONE == 0 && GL_ZERO == 0 && GL_ONE == 1 && GL_SRC_COLOR == 0x300 && GL_ONE_MINUS_SRC_COLOR == 0x301 && GL_SRC_ALPHA == 0x302 && GL_ONE_MINUS_SRC_ALPHA == 0x303 && GL_DST_ALPHA == 0x304, "material/env.rs has these");
_Static_assert(GL_ONE_MINUS_DST_ALPHA == 0x305 && GL_DST_COLOR == 0x306 && GL_ONE_MINUS_DST_COLOR == 0x307, "material/env.rs has these");
_Static_assert(SHADERPERMUTATION_DIFFUSE == (1u << 0) && SHADERPERMUTATION_VERTEXTEXTUREBLEND == (1u << 1) && SHADERPERMUTATION_COLORMAPPING == (1u << 3) && SHADERPERMUTATION_FOGINSIDE == (1u << 5), "material/shader.rs has these");
_Static_assert(SHADERPERMUTATION_FOGOUTSIDE == (1u << 6) && SHADERPERMUTATION_FOGHEIGHTTEXTURE == (1u << 7) && SHADERPERMUTATION_FOGALPHAHACK == (1u << 8) && SHADERPERMUTATION_CUBEFILTER == (1u << 10), "material/shader.rs has these");
_Static_assert(SHADERPERMUTATION_GLOW == (1u << 11) && SHADERPERMUTATION_SPECULAR == (1u << 13) && SHADERPERMUTATION_REFLECTION == (1u << 15) && SHADERPERMUTATION_OFFSETMAPPING == (1u << 16), "material/shader.rs has these");
_Static_assert(SHADERPERMUTATION_OFFSETMAPPING_RELIEFMAPPING == (1u << 17) && SHADERPERMUTATION_SHADOWMAP2D == (1u << 18) && SHADERPERMUTATION_SHADOWMAPVSDCT == (1u << 19), "material/shader.rs has these");
_Static_assert(SHADERPERMUTATION_SHADOWMAPORTHO == (1u << 20) && SHADERPERMUTATION_DEFERREDLIGHTMAP == (1u << 21) && SHADERPERMUTATION_ALPHAKILL == (1u << 22) && SHADERPERMUTATION_REFLECTCUBE == (1u << 23), "material/shader.rs has these");
_Static_assert(SHADERPERMUTATION_NORMALMAPSCROLLBLEND == (1u << 24) && SHADERPERMUTATION_BOUNCEGRID == (1u << 25) && SHADERPERMUTATION_BOUNCEGRIDDIRECTIONAL == (1u << 26) && SHADERPERMUTATION_TRIPPY == (1u << 27), "material/shader.rs has these");
_Static_assert(SHADERPERMUTATION_DEPTHRGB == (1u << 28) && SHADERPERMUTATION_ALPHAGEN_VERTEX == (1u << 29) && SHADERPERMUTATION_SKELETAL == (1u << 30) && SHADERPERMUTATION_OCCLUDE == (1u << 31), "material/shader.rs has these");
_Static_assert(SHADERMODE_GENERIC == 0 && SHADERMODE_VERTEXCOLOR == 4 && SHADERMODE_LIGHTMAP == 5 && SHADERMODE_LIGHTDIRECTIONMAP_MODELSPACE == 6 && SHADERMODE_LIGHTDIRECTIONMAP_TANGENTSPACE == 7, "material/shader.rs has these");
_Static_assert(SHADERMODE_LIGHTDIRECTIONMAP_FORCED_LIGHTMAP == 8 && SHADERMODE_LIGHTDIRECTIONMAP_FORCED_VERTEXCOLOR == 9 && SHADERMODE_LIGHTGRID == 10 && SHADERMODE_LIGHTDIRECTION == 11 && SHADERMODE_LIGHTSOURCE == 12, "material/shader.rs has these");
_Static_assert(SHADERMODE_REFRACTION == 13 && SHADERMODE_WATER == 14 && SHADERMODE_DEFERREDGEOMETRY == 15, "material/shader.rs has these");
_Static_assert(RSURFPASS_BASE == 0 && RSURFPASS_BACKGROUND == 1 && RSURFPASS_RTLIGHT == 2 && RSURFPASS_DEFERREDGEOMETRY == 3, "material/shader.rs has these");
_Static_assert(OFFSETMAPPING_OFF == 0 && OFFSETMAPPING_DEFAULT == 1 && OFFSETMAPPING_LINEAR == 2 && OFFSETMAPPING_RELIEF == 3 && TEXF_ALPHA == 1, "material/shader.rs has these");
_Static_assert(TRANSPARENTSORT_SKY == 0 && TRANSPARENTSORT_HUD == 2 && sizeof(dptransparentsortcategory_t) == 4 && Q3TCMOD_NONE == 0, "material/batch.rs and texture.rs have these");
_Static_assert(PROTOCOL_QUAKEWORLD == 12 && sizeof(protocolversion_t) == 4 && MAX_EDICTS == 32768 && MAX_WATERPLANES == 16 && FOGMASKTABLEWIDTH == 1024 && MAX_LIGHTSTYLES == 256, "material/ has these");
_Static_assert(r_stat_animcache_skeletal_count == 52 && r_stat_animcache_skeletal_bones == 53 && r_stat_animcache_skeletal_maxbones == 54 && r_stat_animcache_shade_count == 55 && r_stat_animcache_shade_vertices == 56, "material/env.rs has these");
_Static_assert(r_stat_animcache_shade_maxvertices == 57 && r_stat_animcache_shape_count == 58 && r_stat_animcache_shape_vertices == 59 && r_stat_animcache_shape_maxvertices == 60 && r_stat_batch_entitycache_count == 138, "material/env.rs has these");
_Static_assert(r_stat_batch_entitycache_surfaces == 139 && r_stat_batch_entitycache_vertices == 140 && r_stat_batch_entitycache_triangles == 141 && r_stat_batch_entityanimate_count == 142, "material/env.rs has these");
_Static_assert(r_stat_batch_entityanimate_surfaces == 143 && r_stat_batch_entityanimate_vertices == 144 && r_stat_batch_entityanimate_triangles == 145 && r_stat_batch_entityskeletal_count == 146, "material/env.rs has these");
_Static_assert(r_stat_batch_entityskeletal_surfaces == 147 && r_stat_batch_entityskeletal_vertices == 148 && r_stat_batch_entityskeletal_triangles == 149 && r_stat_batch_entitystatic_count == 150, "material/env.rs has these");
_Static_assert(r_stat_batch_entitystatic_surfaces == 151 && r_stat_batch_entitystatic_vertices == 152 && r_stat_batch_entitystatic_triangles == 153 && r_stat_batch_entitycustom_count == 154, "material/env.rs has these");
_Static_assert(r_stat_batch_entitycustom_surfaces == 155 && r_stat_batch_entitycustom_vertices == 156 && r_stat_batch_entitycustom_triangles == 157, "material/env.rs has these");

#endif
