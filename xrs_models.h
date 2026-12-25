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
// xonotic-rs: crates/xrs/src/models, the model cache, meshes and materials of model_shared.c.
// Include after quakedef.h and r_shadow.h, only with XRS_RUST. Used by model_shared.c only.

#ifndef XRS_MODELS_H
#define XRS_MODELS_H

/// The engine variables and functions the Rust side uses: Env in models/env.rs, in the same order.
typedef struct xrs_models_env_s
{
	memexpandablearray_t *models;
	model_t **loadmodel;
	const modloader_t *loaders;
	mempool_t *const *tempmempool;
	mempool_t *const *q3shaders_mem;
	const cactive_t *clientstate;
	// cvars
	const int *developer_loading;
	const int *developer_extra;
	const int *gl_paranoid;
	const int *stainmaps_clearonload;
	const float *default_offsetmapping;
	// memory
	void *(*alloc)(mempool_t *pool, size_t size);
	void *(*realloc)(mempool_t *pool, void *data, size_t size);
	void (*free)(void *data);
	size_t (*memsize)(void *data);
	mempool_t *(*allocpool)(const char *name);
	void (*freepool)(mempool_t **pool);
	void (*freetexturepool)(rtexturepool_t **pool);
	void *(*allocrecord)(memexpandablearray_t *l);
	void (*freerecord)(memexpandablearray_t *l, void *record);
	// text
	void (*print)(const char *text);
	void (*printf)(const char *fmt, ...);
	void (*dprintf)(const char *fmt, ...);
	void (*error)(const char *fmt, ...);
	int (*formatted)(char *buffer, size_t buffersize, const char *format, ...);
	void (*truncated)(const char *func, size_t dsize, const char *dst);
	void (*pushloading)(const char *msg, float len_in_parent);
	void (*poploading)(qbool redraw);
	void (*keepalive)(qbool readmessages);
	// files
	unsigned char *(*loadfile)(const char *path, mempool_t *pool, qbool quiet, fs_offset_t *filesizepointer);
	qbool (*writefile)(const char *filename, const void *data, fs_offset_t len);
	const char *(*fileextension)(const char *in);
	void (*stripextension)(const char *in, char *out, size_t size_out);
	unsigned short (*crc)(const unsigned char *data, size_t size);
	// drawing
	r_meshbuffer_t *(*createbuffer)(const void *data, size_t size, const char *name, qbool isindexbuffer, qbool isuniformbuffer, qbool isdynamic, qbool isindex16);
	void (*destroybuffer)(r_meshbuffer_t *buffer);
	void (*skinframe_markused)(skinframe_t *skinframe);
	void (*skinframe_purge)(skinframe_t *skinframe);
	void (*drawnull)(entity_render_t *ent);
	void (*drawsky)(entity_render_t *ent);
	void (*drawwater)(entity_render_t *ent);
	// functions of model_shared.c
	void (*loadshaders)(void);
	void (*framegroupify)(model_t *mod, const char *buf);
	texture_shaderpass_t *(*createpass)(mempool_t *mempool, skinframe_t *skinframe);
	qbool (*loadtexture)(mempool_t *mempool, const char *modelname, texture_t *texture, const char *name, qbool warnmissing, qbool fallback, int defaulttexflags, int defaultmaterialflags);
	shadowmesh_t *(*shadowmesh_begin)(mempool_t *mempool, int maxverts, int maxtriangles);
	shadowmesh_t *(*shadowmesh_finish)(shadowmesh_t *mesh, qbool createvbo);
	void (*decompile_obj)(model_t *model, const char *filename, const char *mtlfilename, const char *originalfilename);
	void (*decompile_smd)(model_t *model, const char *filename, int firstpose, int numposes, qbool writetriangles);
	const char *mapname;
}
xrs_models_env_t;

#define XRS_MODELS_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/models relies on")
XRS_MODELS_LAYOUT(sizeof(xrs_models_env_t) == 50 * 8 && sizeof(modloader_t) == 32);
XRS_MODELS_LAYOUT(sizeof(model_t) == 3272 && sizeof(texture_t) == 1096 && sizeof(msurface_t) == 96 && sizeof(animscene_t) == 48 && sizeof(texture_shaderpass_t) == 1016);
XRS_MODELS_LAYOUT(sizeof(memexpandablearray_t) == 48 && sizeof(memexpandablearray_array_t) == 24 && sizeof(shadowmesh_t) == 168 && offsetof(shadowmesh_t, vertexhashentries) == 160);
XRS_MODELS_LAYOUT(offsetof(model_t, max_surfaces) == 584 && offsetof(model_t, max_textures) == 556 && offsetof(texture_t, mesh_drawflag) == 1080 && offsetof(surfmesh_t, data_vertexhashslot) == 384);
_Static_assert(ca_dedicated == 1 && SHADOWMESHVERTEXHASH == 1024 && MAX_QPATH == 128 && SUPERCONTENTS_SOLID == 1 && sizeof(cactive_t) == 4, "numbers crates/xrs/src/models relies on");
_Static_assert(DRAWFLAG_ADDITIVE == 1 && DRAWFLAG_MODULATE == 2 && DRAWFLAG_2XMODULATE == 3 && DRAWFLAG_SCREEN == 4 && DRAWFLAG_MASK == 0xFF, "numbers crates/xrs/src/models relies on");

// cache.rs
model_t *xrs_models_find(const xrs_models_env_t *env, const char *name, const char *parentname);
void xrs_models_clearused(const xrs_models_env_t *env);
void xrs_models_purgeunused(const xrs_models_env_t *env);
void xrs_models_reload(const xrs_models_env_t *env, const char *message, bool checkdisk);
void xrs_models_unloadall(const xrs_models_env_t *env);
void xrs_models_newmap(const xrs_models_env_t *env);
void xrs_models_print(const xrs_models_env_t *env);
// load.rs
void xrs_models_load(const xrs_models_env_t *env, model_t *mod, bool crash, bool checkdisk);
void xrs_models_unload(const xrs_models_env_t *env, model_t *mod);
// shadowmesh.rs
int xrs_models_shadowmesh_addvertex(shadowmesh_t *mesh, const float *vertex3f);
void xrs_models_shadowmesh_addmesh(const xrs_models_env_t *env, shadowmesh_t *mesh, const float *vertex3f, int numtris, const int *element3i);
void xrs_models_shadowmesh_bounds(const shadowmesh_t *mesh, float *mins, float *maxs, float *center, float *radius);
void xrs_models_collisionmesh(const xrs_models_env_t *env, model_t *mod);
// surfmesh.rs
void xrs_models_setdrawskyandwater(const xrs_models_env_t *env, model_t *mod);
void xrs_models_buildvbos(const xrs_models_env_t *env);
void xrs_models_sortsurfaces(const xrs_models_env_t *env, model_t *mod);
void xrs_models_snapvertices(int count, float *vertices, float snap);
// dynamic.rs
void xrs_models_mesh_reset(model_t *mod);
texture_t *xrs_models_mesh_gettexture(const xrs_models_env_t *env, model_t *mod, const char *name, int drawflags, int texflags, int materialflags);
msurface_t *xrs_models_mesh_addsurface(const xrs_models_env_t *env, model_t *mod, texture_t *tex, bool batchwithprevious);
// custom.rs
void xrs_models_loadmaterial(const xrs_models_env_t *env, mempool_t *mempool, texture_t *texture, const char *name, int supercontents, int materialflags, skinframe_t *skinframe);
void xrs_models_unloadmaterial(const xrs_models_env_t *env, texture_t *texture, bool purgeskins);
// export.rs
void xrs_models_decompile(const xrs_models_env_t *env, model_t *mod, const char *inname);

#endif
