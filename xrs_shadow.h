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
// xonotic-rs: crates/xrs/src/shadow, the CPU maths of realtime lights and view culling.
// Include after quakedef.h and r_shadow.h, only with XRS_RUST.

#ifndef XRS_SHADOW_H
#define XRS_SHADOW_H

// the engine's structs the Rust side mirrors (shadow.rs, shadow/atlas.rs, shadow/bouncegrid.rs, sys.rs)
#define XRS_SHADOW_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/shadow relies on")
XRS_SHADOW_LAYOUT(sizeof(mplane_t) == 24 && offsetof(mplane_t, dist) == 12 && offsetof(mplane_t, type) == 16 && offsetof(mplane_t, signbits) == 20);
XRS_SHADOW_LAYOUT(sizeof(matrix4x4_t) == 64);
XRS_SHADOW_LAYOUT(sizeof(r_viewport_t) == 228 && offsetof(r_viewport_t, viewmatrix) == 64 && offsetof(r_viewport_t, projectmatrix) == 128 && offsetof(r_viewport_t, x) == 192 && offsetof(r_viewport_t, y) == 196 && offsetof(r_viewport_t, width) == 204 && offsetof(r_viewport_t, height) == 208);
XRS_SHADOW_LAYOUT(offsetof(r_refdef_view_t, matrix) == 0 && offsetof(r_refdef_view_t, origin) == 128 && offsetof(r_refdef_view_t, forward) == 140 && offsetof(r_refdef_view_t, right) == 164 && offsetof(r_refdef_view_t, up) == 176);
XRS_SHADOW_LAYOUT(offsetof(r_refdef_view_t, numfrustumplanes) == 188 && offsetof(r_refdef_view_t, frustum) == 192 && offsetof(r_refdef_view_t, useclipplane) == 336 && offsetof(r_refdef_view_t, clipplane) == 340);
XRS_SHADOW_LAYOUT(offsetof(r_refdef_view_t, frustum_x) == 364 && offsetof(r_refdef_view_t, frustum_y) == 368 && offsetof(r_refdef_view_t, frustumcorner) == 372 && offsetof(r_refdef_view_t, useperspective) == 420);
XRS_SHADOW_LAYOUT(offsetof(r_refdef_view_t, ortho_x) == 428 && offsetof(r_refdef_view_t, ortho_y) == 432 && offsetof(r_refdef_view_t, viewport) == 460);
XRS_SHADOW_LAYOUT(sizeof(rtlight_t) == 720 && offsetof(rtlight_t, matrix_lighttoworld) == 0 && offsetof(rtlight_t, matrix_worldtolight) == 64 && offsetof(rtlight_t, color) == 128 && offsetof(rtlight_t, radius) == 140 && offsetof(rtlight_t, style) == 208);
XRS_SHADOW_LAYOUT(offsetof(rtlight_t, ambientscale) == 224 && offsetof(rtlight_t, diffusescale) == 228 && offsetof(rtlight_t, specularscale) == 232 && offsetof(rtlight_t, shadoworigin) == 240 && offsetof(rtlight_t, cullmins) == 252 && offsetof(rtlight_t, cullmaxs) == 264 && offsetof(rtlight_t, trace_timer) == 280);
XRS_SHADOW_LAYOUT(sizeof(dlight_t) == 976 && offsetof(dlight_t, flags) == 240 && offsetof(dlight_t, rtlight) == 256);
XRS_SHADOW_LAYOUT(sizeof(entity_render_t) == 808);
XRS_SHADOW_LAYOUT(sizeof(mod_alloclightmap_row_t) == 8 && offsetof(mod_alloclightmap_row_t, currentX) == 4);
XRS_SHADOW_LAYOUT(offsetof(mod_alloclightmap_state_t, height) == 4 && offsetof(mod_alloclightmap_state_t, currentY) == 8 && offsetof(mod_alloclightmap_state_t, rows) == 16);
XRS_SHADOW_LAYOUT(sizeof(r_shadow_bouncegrid_settings_t) == 76 && offsetof(r_shadow_bouncegrid_settings_t, floatcolors) == 8 && offsetof(r_shadow_bouncegrid_settings_t, hitmodels) == 16 && offsetof(r_shadow_bouncegrid_settings_t, maxphotons) == 40 && offsetof(r_shadow_bouncegrid_settings_t, spacing) == 48 && offsetof(r_shadow_bouncegrid_settings_t, subsamples) == 72);
XRS_SHADOW_LAYOUT(sizeof(r_shadow_bouncegrid_photon_path_t) == 36 && sizeof(r_shadow_bouncegrid_photon_t) == 444 && offsetof(r_shadow_bouncegrid_photon_t, numpaths) == 44 && offsetof(r_shadow_bouncegrid_photon_t, paths) == 48 && PHOTON_MAX_PATHS == 11);
XRS_SHADOW_LAYOUT(offsetof(r_shadow_bouncegrid_state_t, createtexture) == 79 && offsetof(r_shadow_bouncegrid_state_t, matrix) == 88 && offsetof(r_shadow_bouncegrid_state_t, lastupdatetime) == 160 && offsetof(r_shadow_bouncegrid_state_t, resolution) == 168 && offsetof(r_shadow_bouncegrid_state_t, numpixels) == 180);
XRS_SHADOW_LAYOUT(offsetof(r_shadow_bouncegrid_state_t, spacing) == 196 && offsetof(r_shadow_bouncegrid_state_t, mins) == 220 && offsetof(r_shadow_bouncegrid_state_t, size) == 244 && offsetof(r_shadow_bouncegrid_state_t, highpixels) == 264 && offsetof(r_shadow_bouncegrid_state_t, fp16pixels) == 296 && offsetof(r_shadow_bouncegrid_state_t, photons) == 312);
XRS_SHADOW_LAYOUT(sizeof(trace_t) == 144 && offsetof(trace_t, fraction) == 8 && offsetof(trace_t, endpos) == 16 && offsetof(trace_t, plane) == 40);
_Static_assert(RENDER_VIEWMODEL == 4 && RENDER_EXTERIORMODEL == 8 && RENDER_WORLDOBJECT == 64 && RENDER_SHADOW == 65536 && RENDER_LIGHT == 131072 && RENDER_NOSELFSHADOW == 262144 && RENDER_NODEPTHTEST == 1048576, "constants crates/xrs/src/shadow relies on");
_Static_assert(MATERIALFLAG_ALPHA == 0x2 && MATERIALFLAG_ALPHATEST == 0x800 && MATERIALFLAG_WATERSHADER == 0x40000 && MATERIALFLAG_REFRACTION == 0x80000 && MAX_LIGHTSTYLES == 256 && mod_sprite == 2, "constants crates/xrs/src/shadow relies on");

// view.rs
void xrs_view_setfrustum(r_refdef_view_t *view, const int *scissor, double nearclip, double farclip);
bool xrs_view_scissorforbox(const r_refdef_view_t *view, const float *mins, const float *maxs, int *scissor);
void xrs_shadow_casterplanes(rtlight_t *rtlight, const r_refdef_view_t *view, int trippy);

// visible.rs
/// CanSee there
typedef struct xrs_cansee_s
{
	model_t *model;
	void (*trace)(const float *start, const float *end, bool cached, double *endpos);
	int usevieworigin;
	int entityocclusion;
}
xrs_cansee_t;
/// SeeSettings there
typedef struct xrs_seesettings_s
{
	int samples;
	int tempsamples;
	float eyejitter;
	float enlarge;
	float expand;
	float pad;
	float delay;
}
xrs_seesettings_t;
/// EntityVisible there
typedef struct xrs_entityvisible_s
{
	entity_render_t **entities;
	unsigned char *visible;
	const r_refdef_view_t *view;
	model_t *world;
	const unsigned char *leafvisible;
	double realtime;
	int numentities;
	int rendermask;
	int world_novis;
	int trippy;
	int cullbytrace;
	xrs_seesettings_t see;
	xrs_cansee_t cansee;
}
xrs_entityvisible_t;
/// LightEntities there
typedef struct xrs_lightentities_s
{
	entity_render_t **entities;
	const unsigned char *visible;
	model_t *world;
	const unsigned char *leafpvs;
	entity_render_t **lights[2]; // [1]: RENDER_NOSELFSHADOW
	entity_render_t **shadows[2];
	int numlights[2];
	int numshadows[2];
	int numentities;
	int trippy;
}
xrs_lightentities_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_cansee_t) == 24 && sizeof(xrs_seesettings_t) == 28);
XRS_SHADOW_LAYOUT(sizeof(xrs_entityvisible_t) == 120 && offsetof(xrs_entityvisible_t, realtime) == 40 && offsetof(xrs_entityvisible_t, see) == 68 && offsetof(xrs_entityvisible_t, cansee) == 96);
XRS_SHADOW_LAYOUT(sizeof(xrs_lightentities_t) == 88 && offsetof(xrs_lightentities_t, numlights) == 64);
bool xrs_canseebox(const xrs_cansee_t *c, int numsamples, float eyejitter, float enlarge, float expand, float pad, const float *eye, const float *mins, const float *maxs);
void xrs_view_entityvisible(const xrs_entityvisible_t *v);
void xrs_shadow_lightentities(xrs_lightentities_t *s, const rtlight_t *rtlight);
/// fills in what R_CanSeeBox uses (gl_rmain.c)
void R_CanSee_Setup(xrs_cansee_t *c);

// sides.rs
/// ChooseSides there
typedef struct xrs_choosesides_s
{
	const float *vertex3f;
	const int *element3i;
	const matrix4x4_t *worldtolight;
	const float *origin;
	const float *direction;
	const float *lightmins;
	const float *lightmaxs;
	const float *surfacemins;
	const float *surfacemaxs;
	int *totals;
	unsigned char *sides;
	int *sideslist;
	int *numsides;
	int firsttriangle;
	int numtriangles;
	int frontside;
	float bias;
}
xrs_choosesides_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_choosesides_t) == 120 && offsetof(xrs_choosesides_t, firsttriangle) == 104);
int xrs_shadow_trianglesides(const float *p1, const float *p2, const float *p3, float bias);
int xrs_shadow_spheresides(const float *p, float radius, float bias);
int xrs_shadow_surfacesides(const msurface_t *surfaces, const int *list, int num, unsigned char *sides, const matrix4x4_t *worldtolight, float bias);
int xrs_shadow_entitysides(entity_render_t *const *entities, int num, unsigned char *sides, int mask, const matrix4x4_t *worldtolight, float bias);
int xrs_shadow_frustumsides(const rtlight_t *rtlight, const r_refdef_view_t *view, float size, float border, double nearclip, double farclip);
int xrs_shadow_choosesides(const xrs_choosesides_t *c);
int xrs_shadow_sidelists(const int *elements, int num, const int *totals, const unsigned char *sides, const int *list, int *out, int *offsets);

// atlas.rs
void xrs_atlas_reset(mod_alloclightmap_state_t *state);
bool xrs_atlas_block(mod_alloclightmap_state_t *state, int width, int height, int *outx, int *outy);
int xrs_shadow_sidesize(const rtlight_t *rtlight, const float *vieworigin, float precision, int minsize, int maxsize, int border);
void xrs_shadow_packatlas(mod_alloclightmap_state_t *state, rtlight_t **lights, int numlights, int border, int texturesize, int modelsize, int *modelx, int *modely);

// prepare.rs
/// LightFrame there
typedef struct xrs_lightframe_s
{
	const r_refdef_view_t *view;
	entity_render_t **entities;
	const unsigned char *entityvisible;
	model_t *world;
	entity_render_t *worldentity;
	const unsigned char *leafvisible;
	const float *rtstylevalue;
	const unsigned short *stylevalue;
	int *stat_lights;
	rtexture_t *whitecube;
	int *leaflist;
	unsigned char *leafpvs;
	int *surfacelist;
	unsigned char *surfacepvs;
	unsigned char *shadowtrispvs;
	unsigned char *lighttrispvs;
	unsigned char *visitingleafpvs;
	entity_render_t **lights[2]; // [1]: RENDER_NOSELFSHADOW
	entity_render_t **shadows[2];
	void (*compilelight)(rtlight_t *rtlight);
	rtexture_t *(*getcubemap)(const char *basename);
	qbool (*animate)(entity_render_t *ent, qbool wantnormals, qbool wanttangents);
	void *(*store)(size_t size, void *data);
	double realtime;
	int numentities;
	float intensityscale;
	float precision;
	int minsize;
	int maxsize;
	int border;
	int trippy;
	int compile;
	int cullpvs;
	int culltrace;
	int bouncegrid;
	int bouncegridstatic;
	xrs_seesettings_t see;
	xrs_cansee_t cansee;
	bool shadowmapping;
	bool deferred;
	bool worldshadows;
	bool dlightshadows;
}
xrs_lightframe_t;
/// SceneLights there
typedef struct xrs_scenelights_s
{
	const memexpandablearray_t *world;
	rtlight_t **dynamic;
	rtlight_t ***list;
	int *num;
	int *max;
	rtlight_t **(*resize)(rtlight_t **list, int max);
	int numdynamic;
	int lightflag;
	int debuglight;
	int flashblend;
	bool rtdlight;
}
xrs_scenelights_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_lightframe_t) == 320 && offsetof(xrs_lightframe_t, lights) == 136 && offsetof(xrs_lightframe_t, realtime) == 200);
XRS_SHADOW_LAYOUT(offsetof(xrs_lightframe_t, see) == 256 && offsetof(xrs_lightframe_t, cansee) == 288 && offsetof(xrs_lightframe_t, shadowmapping) == 312);
XRS_SHADOW_LAYOUT(sizeof(xrs_scenelights_t) == 72 && offsetof(xrs_scenelights_t, numdynamic) == 48 && offsetof(xrs_scenelights_t, rtdlight) == 64);
void xrs_shadow_preparelight(const xrs_lightframe_t *f, rtlight_t *rtlight);
void xrs_shadow_preparelights(const xrs_lightframe_t *f, const xrs_scenelights_t *s);

// draw.rs
/// LightDraw there
typedef struct xrs_lightdraw_s
{
	rsurfacestate_t *surface;
	const r_refdef_view_t *view;
	model_t *world;
	entity_render_t *worldentity;
	const matrix4x4_t *attenuationxyz;
	const matrix4x4_t *attenuationz;
	unsigned char *surfacesides;
	unsigned char *entitysides[2];
	qbool (*scissor)(const float *mins, const float *maxs);
	void (*activate)(const entity_render_t *ent, qbool wantnormals, qbool wanttangents, qbool prepass);
	void (*activelight)(const rtlight_t *rtlight);
	void (*shadowmap)(int side, int size, int x, int y);
	void (*worldshadow)(int numsurfaces, int *surfacelist, const unsigned char *trispvs, const unsigned char *surfacesides);
	void (*lighting)(qbool transparent, qbool shadowmapping, qbool noselfshadowpass);
	void (*visiblelighting)(qbool transparent);
	void (*deferredlight)(qbool shadowmapping);
	double nearclip;
	double farclip;
	int border;
	bool compiledshadows;
	bool shadowmapping;
	bool deferred;
	bool showlighting;
}
xrs_lightdraw_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_lightdraw_t) == 160 && offsetof(xrs_lightdraw_t, scissor) == 72 && offsetof(xrs_lightdraw_t, nearclip) == 136 && offsetof(xrs_lightdraw_t, border) == 152 && offsetof(xrs_lightdraw_t, showlighting) == 159);
void xrs_shadow_drawlightshadowmaps(const xrs_lightdraw_t *d, rtlight_t *rtlight);
void xrs_shadow_drawlight(const xrs_lightdraw_t *d, const rtlight_t *rtlight);
void xrs_shadow_entitylight(rsurfacestate_t *rs, const entity_render_t *ent, const matrix4x4_t *attenuationxyz, const matrix4x4_t *attenuationz);

// corona.rs
/// Coronas there
typedef struct xrs_coronas_s
{
	const r_refdef_view_t *view;
	const memexpandablearray_t *world;
	rtlight_t **dynamic;
	void (*query)(rtlight_t *rtlight, float zdist, float scale);
	void (*queried)(void);
	void (*result)(const rtlight_t *rtlight);
	bool (*sees)(const float *point);
	void (*draw)(const rtlight_t *rtlight, const float *color, float scale, bool negated, bool occluded);
	int numdynamic;
	int lightflag;
	int debuglight;
	float intensity;
	float sizescale;
	bool usequery;
}
xrs_coronas_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_coronas_t) == 88 && offsetof(xrs_coronas_t, numdynamic) == 64 && offsetof(xrs_coronas_t, usequery) == 84);
void xrs_shadow_coronas(const xrs_coronas_t *c);

// lights.rs
void xrs_shadow_updatelight(rtlight_t *rtlight, int isstatic, const matrix4x4_t *matrix, const float *color, int style, int shadow, float corona, float coronasizescale, float ambientscale, float diffusescale, float specularscale, int flags, float radiusscale);
/// LightCompile there
typedef struct xrs_lightcompile_s
{
	entity_render_t *worldentity;
	model_t *world;
	int *leaflist;
	unsigned char *leafpvs;
	int *surfacelist;
	unsigned char *surfacepvs;
	unsigned char *shadowtrispvs;
	unsigned char *lighttrispvs;
	unsigned char *visitingleafpvs;
	rtlight_t **compiling;
	void (*mark)(void);
	void (*release)(void);
	void *(*alloc)(size_t size);
}
xrs_lightcompile_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_lightcompile_t) == 104);
void xrs_shadow_compilelight(const xrs_lightcompile_t *f, rtlight_t *rtlight, int *counts);

// lightfile.rs
/// WorldLight there
typedef struct xrs_worldlight_s
{
	vec3_t origin;
	float radius;
	vec3_t color;
	int style;
	float corona;
	vec3_t angles;
	float coronasizescale;
	float ambientscale;
	float diffusescale;
	float specularscale;
	int flags;
	int shadow;
	char cubemapname[MAX_QPATH];
}
xrs_worldlight_t;
/// LightsLine there
typedef struct xrs_lightsline_s
{
	vec3_t origin;
	float falloff;
	vec3_t color;
	float subtract;
	vec3_t spotdir;
	float spotcone;
	float distbias;
	int style;
}
xrs_lightsline_t;
/// LightsEnd there
typedef struct xrs_lightsend_s
{
	int line;
	int found;
	bool trailing;
}
xrs_lightsend_t;
/// MapEntities there
typedef struct xrs_mapentities_s
{
	const char *data;
	char *token;
	unsigned *token_len;
	void (*copykey)(char *key, const char *token);
	int (*scan)(const char *text, float *v);
	void (*add)(const xrs_worldlight_t *light);
	float sizescale;
	bool q3;
}
xrs_mapentities_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_worldlight_t) == 200 && offsetof(xrs_worldlight_t, cubemapname) == 72 && MAX_QPATH == 128);
XRS_SHADOW_LAYOUT(sizeof(xrs_lightsline_t) == 56 && sizeof(xrs_lightsend_t) == 12 && sizeof(xrs_mapentities_t) == 56);
void xrs_shadow_readrtlights(char *text, int (*scan)(const char *text, xrs_worldlight_t *light), void (*add)(const xrs_worldlight_t *light), xrs_lightsend_t *end);
void xrs_shadow_readlights(char *text, int (*scan)(const char *text, xrs_lightsline_t *light), void (*add)(const xrs_worldlight_t *light), xrs_lightsend_t *end);
size_t xrs_shadow_writertlights(const memexpandablearray_t *world, char **buf, size_t room, size_t (*print)(char *line, size_t size, const dlight_t *light, int detail), char *(*grow)(char *buf, size_t used, size_t size));
void xrs_shadow_readmaplights(const xrs_mapentities_t *m);

// model.rs
float xrs_shadow_modelaxes(const r_refdef_view_t *view, float *dir, const float *focus, float *forward, float *right, float *origin);
void xrs_shadow_modelbox(const float *origin, const float *dir, const float *forward, const float *right, float distance, float radius, float *mins, float *maxs);

// bouncegrid
/// GridWorld in bouncegrid/spacing.rs
typedef struct xrs_bouncegrid_world_s
{
	const memexpandablearray_t *lights;
	float mins[3];
	float maxs[3];
	float vieworigin[3];
	int dynamic[3];
	int maxsize;
}
xrs_bouncegrid_world_t;
/// Assign in bouncegrid/assign.rs
typedef struct xrs_bouncegrid_assign_s
{
	const memexpandablearray_t *worldlights;
	rtlight_t **lights;
	model_t *world;
	const unsigned char *leafvisible;
	const r_refdef_view_t *view;
	const unsigned short *stylevalue;
	float (*refractiveindex)(const float *point);
	double realtime;
	int numlights;
	int lightflag;
	float intensityscale;
	int styled;
	int debuglight;
	int trippy;
	int cullbytrace;
	xrs_seesettings_t see;
	xrs_cansee_t cansee;
}
xrs_bouncegrid_assign_t;
/// Tracer in bouncegrid/trace.rs
typedef struct xrs_bouncegrid_tracer_s
{
	const r_shadow_bouncegrid_state_t *state;
	const r_refdef_view_t *view;
	void (*trace)(const float *start, const float *end, trace_t *out);
	float (*refractiveindex)(const float *point);
	int cullpaths;
	int trippy;
}
xrs_bouncegrid_tracer_t;
XRS_SHADOW_LAYOUT(sizeof(xrs_bouncegrid_world_t) == 64 && offsetof(xrs_bouncegrid_world_t, maxsize) == 56);
XRS_SHADOW_LAYOUT(sizeof(xrs_bouncegrid_assign_t) == 144 && offsetof(xrs_bouncegrid_assign_t, realtime) == 56 && offsetof(xrs_bouncegrid_assign_t, see) == 92 && offsetof(xrs_bouncegrid_assign_t, cansee) == 120);
XRS_SHADOW_LAYOUT(sizeof(xrs_bouncegrid_tracer_t) == 40);
struct xrs_pathsort_s;
int xrs_bouncegrid_spacing(r_shadow_bouncegrid_state_t *state, const xrs_bouncegrid_world_t *world);
void xrs_bouncegrid_assignphotons(r_shadow_bouncegrid_state_t *state, const xrs_bouncegrid_assign_t *a, int *counts);
void xrs_bouncegrid_tracephoton(const xrs_bouncegrid_tracer_t *t, r_shadow_bouncegrid_photon_t *p);
struct xrs_pathsort_s *xrs_bouncegrid_sortpaths(const r_shadow_bouncegrid_state_t *state);
void xrs_bouncegrid_freepaths(struct xrs_pathsort_s *paths);
void xrs_bouncegrid_slice(const r_shadow_bouncegrid_state_t *state, const struct xrs_pathsort_s *paths, int z);
void xrs_bouncegrid_blur(r_shadow_bouncegrid_state_t *state);
void xrs_bouncegrid_directions(const r_shadow_bouncegrid_state_t *state);
void xrs_bouncegrid_tobgra8(const r_shadow_bouncegrid_state_t *state);
void xrs_bouncegrid_tohalf(const r_shadow_bouncegrid_state_t *state);

#endif
