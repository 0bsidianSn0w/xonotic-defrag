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
// xonotic-rs: crates/xrs/src/surf, the visibility, light and lightmap code of gl_rsurf.c.
// Include after quakedef.h, r_shadow.h and portals.h, only with XRS_RUST. Used by gl_rsurf.c only.

#ifndef XRS_SURF_H
#define XRS_SURF_H

/// The engine variables and functions the Rust side uses: Env in surf/env.rs, in the same order.
typedef struct xrs_surf_env_s
{
	rsurfacestate_t *rsurface;
	int *stats;
	model_t *const *worldmodel;
	entity_render_t *const *worldentity;
	// r_refdef.view
	const vec3_t *view_origin;
	const vec3_t *view_forward;
	const mplane_t *frustum;
	const int *numfrustumplanes;
	const qbool *usecustompvs;
	const int *usevieworiginculling;
	const int *cullface_back;
	// r_refdef.viewcache
	unsigned char *const *leafvisible;
	unsigned char *const *surfacevisible;
	unsigned char **pvsbits;
	qbool *novis;
	const double *realtime;
	mempool_t *const *mempool;
	const qbool *renderingwater;
	const qbool *usingdeferredprepass;
	rtlight_t *const *compilingrtlight;
	svbsp_t *svbsp;
	// cvars
	const int *r_trippy;
	const int *r_novis;
	const int *r_lockpvs;
	const int *r_lockvisibility;
	const int *r_useportalculling;
	const int *r_usesurfaceculling;
	const float *r_nearclip;
	const int *r_vis_trace;
	const int *r_vis_trace_surfaces;
	const int *r_vis_trace_samples;
	const float *r_vis_trace_samples_value;
	const float *r_vis_trace_eyejitter;
	const float *r_vis_trace_enlarge;
	const float *r_vis_trace_expand;
	const float *r_vis_trace_pad;
	const float *r_vis_trace_delay;
	const int *sortsurfaces;
	const int *frontsidecasting;
	const int *compileportalculling;
	const int *dlight_portalculling;
	const int *compilesvbsp;
	const int *dlight_svbspculling;
	const int *usebihculling;
	const int *developer_extra;
	const int *sortsurfacesbynearest;
	// functions
	qbool (*canseebox)(int numsamples, vec_t eyejitter, vec_t entboxenlarge, vec_t entboxexpand, vec_t pad, vec3_t eye, vec3_t entboxmins, vec3_t entboxmaxs);
	texture_t *(*currenttexture)(texture_t *t);
	void (*activate)(const entity_render_t *ent, qbool wantnormals, qbool wanttangents, qbool prepass);
	void (*addwaterplane)(msurface_t *surface, int entno);
	void *(*framedata_alloc)(size_t size);
	void (*framedata_mark)(void);
	void (*framedata_return)(void);
	void (*svbsp_init)(svbsp_t *b, const float *origin, int maxnodes, svbsp_node_t *nodes);
	int (*svbsp_add)(svbsp_t *b, int numpoints, const float *points, int insertoccluder, void (*fragmentcallback)(void *fragmentcallback_pointer1, int fragmentcallback_number1, svbsp_t *b, int numpoints, const float *points), void *fragmentcallback_pointer1, int fragmentcallback_number1);
	void (*portal_visibility)(model_t *model, const vec3_t eye, int *leaflist, unsigned char *leafpvs, int *numleafspointer, int *surfacelist, unsigned char *surfacepvs, int *numsurfacespointer, const mplane_t *frustumplanes, int numfrustumplanes, int exact, const float *boxmins, const float *boxmaxs, float *updateleafsmins, float *updateleafsmaxs, unsigned char *shadowtrispvs, unsigned char *lighttrispvs, unsigned char *visitingleafpvs);
	void (*dprintf)(const char *fmt, ...);
	void (*cullface)(int state);
	void (*prepare)(int batchneed, int texturenumsurfaces, const msurface_t **texturesurfacelist);
	void (*prepare_vertex3f)(int numvertices, const float *vertex3f, const r_meshbuffer_t *buffer, int bufferoffset);
	void (*drawbatch)(void);
	void (*renderlighting)(int texturenumsurfaces, const msurface_t **texturesurfacelist);
	void (*addtransparent)(unsigned int category, const float *center, const entity_render_t *ent, int surfacenumber);
}
xrs_surf_env_t;

#define XRS_SURF_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/surf relies on")
XRS_SURF_LAYOUT(sizeof(xrs_surf_env_t) == 63 * 8);
XRS_SURF_LAYOUT(sizeof(svbsp_node_t) == 32 && offsetof(svbsp_node_t, plane) == 16);
XRS_SURF_LAYOUT(sizeof(svbsp_t) == 72 && offsetof(svbsp_t, nodes) == 24 && offsetof(svbsp_t, stat_occluders_rejected) == 36 && offsetof(svbsp_t, stat_queries_fragments_accepted) == 64);
XRS_SURF_LAYOUT(sizeof(mportal_t) == 96 && offsetof(mportal_t, numpoints) == 24 && offsetof(mportal_t, mins) == 40 && offsetof(mportal_t, tracetime) == 88 && sizeof(mvertex_t) == sizeof(vec3_t));
XRS_SURF_LAYOUT(sizeof(bih_node_t) == 60 && offsetof(bih_node_t, frontmin) == 36 && sizeof(bih_leaf_t) == 40 && offsetof(bih_leaf_t, itemindex) == 36);
XRS_SURF_LAYOUT(sizeof(mnode_t) == 80 && offsetof(mnode_t, children) == 56 && offsetof(msurface_lightmapinfo_t, stainsamples) == 32);
_Static_assert(r_stat_world_leafs == 6 && r_stat_world_portals == 7 && r_stat_lights_shadowtriangles == 22 && r_stat_lights_dynamicshadowtriangles == 23, "numbers crates/xrs/src/surf relies on");
_Static_assert(TRANSPARENTSORT_SKY == 0 && TRANSPARENTSORT_HUD == 2 && MAX_EDICTS == 32768 && MAXLIGHTMAPS == 4 && BIH_UNORDERED == 3 && BIH_RENDERTRIANGLE == 6 && BIH_MAXUNORDEREDCHILDREN == 8, "numbers crates/xrs/src/surf relies on");

// world.rs
void xrs_surf_worldvisibility(const xrs_surf_env_t *env, bool forcenovis);
// lightinfo.rs
void xrs_surf_lightinfo(const xrs_surf_env_t *env, const entity_render_t *ent, const float *relativelightorigin, float lightradius, float *outmins, float *outmaxs, int *outleaflist, unsigned char *outleafpvs, int *outnumleafspointer, int *outsurfacelist, unsigned char *outsurfacepvs, int *outnumsurfacespointer, unsigned char *outshadowtrispvs, unsigned char *outlighttrispvs, unsigned char *visitingleafpvs, int numfrustumplanes, const mplane_t *frustumplanes, bool noocclusion);
// draw.rs
void xrs_surf_addwaterplanes(const xrs_surf_env_t *env, const entity_render_t *ent);
void xrs_surf_drawshadowmap(const xrs_surf_env_t *env, int side, const entity_render_t *ent, int numsurfaces, const int *surfacelist, const unsigned char *surfacesides, const float *lightmins, const float *lightmaxs);
void xrs_surf_drawlight(const xrs_surf_env_t *env, const entity_render_t *ent, int numsurfaces, const int *surfacelist);
// lightmap.rs
void xrs_surf_lightmap(const msurface_lightmapinfo_t *info, bool haslight, const unsigned short *lightstylevalue, int size, unsigned char *out);
void xrs_surf_deluxemap(const msurface_lightmapinfo_t *info, const unsigned short *lightstylevalue, int size, unsigned char *out);
void xrs_surf_stain(const model_t *model, const matrix4x4_t *matrix, const float *origin, float radius, const float *color);

#endif
