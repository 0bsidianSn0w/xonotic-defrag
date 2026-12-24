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
// xonotic-rs: crates/xrs/src/rmain, what gl_rmain.c does for every frame, entity and batch.
// Include after quakedef.h, r_shadow.h and xrs_material.h, only with XRS_RUST. Used by gl_rmain.c only.

#ifndef XRS_RMAIN_H
#define XRS_RMAIN_H

struct r_skinframe_s;

/// The engine variables and functions the Rust side uses: Env in rmain/env.rs, in the same order.
typedef struct xrs_rmain_env_s
{
	const xrs_material_env_t *material;
	rsurfacestate_t *rsurface;
	int *stats;
	// the scene
	entity_render_t **const *entities;
	const int *numentities;
	unsigned char *const *entityvisible;
	entity_render_t *const *worldentity;
	// matrices
	qbool *modelmatrixchanged;
	matrix4x4_t *modelmatrix;
	const matrix4x4_t *viewmatrix;
	const matrix4x4_t *projectionmatrix;
	matrix4x4_t *modelviewmatrix;
	matrix4x4_t *modelviewprojectionmatrix;
	float *modelview16f;
	float *modelviewprojection16f;
	// memory and buffers
	void *(*alloc)(size_t size);
	void (*free)(void *data);
	void (*setcvar)(cvar_t *var, float value);
	void (*error)(const char *error, ...);
	cvar_t *framedatasize;
	cvar_t *buffermegs;
	const int *persistent;
	const qbool *bufferstorage;
	const int *uniformalignment;
	r_meshbuffer_t *(*createbuffer)(const void *data, size_t size, const char *name, qbool isindexbuffer, qbool isuniformbuffer, qbool isdynamic, qbool isindex16);
	r_meshbuffer_t *(*createstream)(size_t size, const char *name, qbool isindexbuffer, qbool isuniformbuffer, qbool isindex16);
	void (*updatebuffer)(r_meshbuffer_t *buffer, const void *data, size_t size, qbool subdata, size_t offset);
	void (*destroybuffer)(r_meshbuffer_t *buffer);
	// OpenGL (addresses of the function pointers)
	GLsync (GLAPIENTRY **fencesync)(GLenum condition, GLbitfield flags);
	GLenum (GLAPIENTRY **clientwaitsync)(GLsync sync, GLbitfield flags, GLuint64 timeout);
	void (GLAPIENTRY **deletesync)(GLsync sync);
	// drawing
	void *const *glstate; // gl_backend.c's gl_state
	const int *paranoid;
	void (*vertexpointer)(int components, int gltype, size_t stride, const void *pointer, const r_meshbuffer_t *vertexbuffer, size_t bufferoffset);
	void (*draw)(int firstvertex, int numvertices, int firsttriangle, int numtriangles, const int *element3i, const r_meshbuffer_t *element3i_indexbuffer, int element3i_bufferoffset, const unsigned short *element3s, const r_meshbuffer_t *element3s_indexbuffer, int element3s_bufferoffset);
	// entities
	qbool (*animcache)(entity_render_t *ent, qbool wantnormals, qbool wanttangents);
	void (*decals_fade)(entity_render_t *ent);
	void (*decals_splat)(void);
	void (*decals_draw)(entity_render_t *ent);
	const int *decals_queued;
	const int *r_showsurfaces;
	const int *r_drawdecals;
	// textures
	struct r_skinframe_s *skinframes;
	void *(*allocrecord)(memexpandablearray_t *l);
	void (*purgeskinframe)(skinframe_t *s);
	void (*stripextension)(const char *in, char *out, size_t size_out);
}
xrs_rmain_env_t;

#define XRS_RMAIN_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/rmain relies on")
XRS_RMAIN_LAYOUT(sizeof(xrs_rmain_env_t) == 46 * 8);
XRS_RMAIN_LAYOUT(offsetof(entity_render_t, animcache_skeletaltransform3x4size) + 4 - offsetof(entity_render_t, animcache_vertex3f) == 15 * 8);
_Static_assert(r_stat_totaldecals == 14 && r_stat_framedatacurrent == 42 && r_stat_framedatasize == 43 && r_stat_bufferdatacurrent_vertex == 44 && r_stat_bufferdatasize_vertex == 48, "numbers crates/xrs/src/rmain relies on");
_Static_assert(R_BUFFERDATA_VERTEX == 0 && R_BUFFERDATA_INDEX16 == 1 && R_BUFFERDATA_INDEX32 == 2 && R_BUFFERDATA_UNIFORM == 3 && R_BUFFERDATA_COUNT == 4, "numbers crates/xrs/src/rmain relies on");
_Static_assert(TEXF_IMPORTANTBITS == 0x119E7 && TEXF_FORCE_RELOAD == 0x80000000 && MAX_QPATH == 128, "numbers crates/xrs/src/rmain relies on");

/// the address of gl_backend.c's gl_state
extern void *const xrs_gl_state;

// framedata.rs
void xrs_rmain_framedata_reset(const xrs_rmain_env_t *env);
void xrs_rmain_framedata_newframe(const xrs_rmain_env_t *env);
void *xrs_rmain_framedata_alloc(const xrs_rmain_env_t *env, size_t size);
void xrs_rmain_framedata_setmark(void);
void xrs_rmain_framedata_returntomark(void);
// buffers.rs
void xrs_rmain_bufferdata_reset(const xrs_rmain_env_t *env);
void xrs_rmain_bufferdata_newframe(const xrs_rmain_env_t *env);
r_meshbuffer_t *xrs_rmain_bufferdata_store(const xrs_rmain_env_t *env, size_t size, const void *data, int type, int *returnbufferoffset);
// upload.rs
void xrs_rmain_uploadbuffers(const xrs_rmain_env_t *env);
void xrs_rmain_drawbatch(const xrs_rmain_env_t *env);
// matrix.rs
void xrs_rmain_entitymatrix(const xrs_rmain_env_t *env, const matrix4x4_t *matrix);
// entities.rs
void xrs_rmain_animcache_clear(const xrs_rmain_env_t *env);
void xrs_rmain_animcache_visible(const xrs_rmain_env_t *env);
void xrs_rmain_decals(const xrs_rmain_env_t *env);
// sky.rs
bool xrs_rmain_bounds(const matrix4x4_t *matrix, const float *vertex3f, int count, float *mins, float *maxs);
// skinframe.rs
skinframe_t *xrs_rmain_skinframe_find(const xrs_rmain_env_t *env, const char *name, int textureflags, int comparewidth, int compareheight, int comparecrc, bool add);
void xrs_rmain_averagecolor(const unsigned char *data, int count, const unsigned int *palette, float *out);
void xrs_rmain_fogmask(const unsigned char *from, unsigned char *to, int count);

#endif
