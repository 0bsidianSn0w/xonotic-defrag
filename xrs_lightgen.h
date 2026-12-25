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
// xonotic-rs: crates/xrs/src/lightgen, the mod_generatelightmaps command of model_shared.c.
// Include after quakedef.h, svbsp.h and r_shadow.h, only with XRS_RUST. Used by model_shared.c only.

#ifndef XRS_LIGHTGEN_H
#define XRS_LIGHTGEN_H

/// The engine variables and functions the Rust side uses: Env in lightgen/env.rs, in the same order.
typedef struct xrs_lightgen_env_s
{
	mempool_t *const *tempmempool;
	model_t *const *worldmodel;
	const unsigned int *maxtexturesize;
	// cvars; three each: lightmap, vertices, light grid
	const int *samples[3];
	const float *radius[3];
	const int *borderpixels;
	const int *texturesize;
	const int *nolightmaps;
	const float *unitspersample;
	const float *attenuation_bias;
	const float *attenuation_scale;
	// functions
	void *(*alloc)(mempool_t *pool, size_t size);
	void (*free)(void *data);
	int (*formatted)(char *buffer, size_t buffersize, const char *format, ...);
	int (*lightinfo)(unsigned int lightindex, float *origin, float *radius, float *color);
	void (*svbsp_init)(svbsp_t *b, const float *origin, int maxnodes, svbsp_node_t *nodes);
	int (*svbsp_add)(svbsp_t *b, int numpoints, const float *points, int insertoccluder, void (*fragmentcallback)(void *fragmentcallback_pointer1, int fragmentcallback_number1, svbsp_t *b, int numpoints, const float *points), void *fragmentcallback_pointer1, int fragmentcallback_number1);
	void (*rows_init)(mod_alloclightmap_state_t *state, mempool_t *mempool, int width, int height);
	void (*rows_free)(mod_alloclightmap_state_t *state);
	void (*rows_reset)(mod_alloclightmap_state_t *state);
	qbool (*rows_block)(mod_alloclightmap_state_t *state, int blockwidth, int blockheight, int *outx, int *outy);
	rtexturepool_t *(*alloctexturepool)(void);
	rtexture_t *(*loadtexture)(rtexturepool_t *pool, const char *name, int size, const unsigned char *pixels);
	void (*freetexture)(rtexture_t *rt);
	void (*destroybuffer)(r_meshbuffer_t *buffer);
	void (*lightpoint)(model_t *model, const vec3_t pos, vec3_t ambient, vec3_t diffuse, vec3_t lightdir);
}
xrs_lightgen_env_t;

#define XRS_LIGHTGEN_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/lightgen relies on")
XRS_LIGHTGEN_LAYOUT(sizeof(xrs_lightgen_env_t) == 30 * 8 && sizeof(mod_alloclightmap_state_t) == 24 && sizeof(svbsp_t) == 72 && sizeof(svbsp_node_t) == 32);
XRS_LIGHTGEN_LAYOUT(sizeof(surfmesh_t) == 400 && sizeof(q3dlightgrid_t) == 8 && sizeof(trace_t) == 144);
_Static_assert((MATERIALFLAGMASK_TRANSLUCENT | MATERIALFLAG_NOSHADOW) == 0xC5A90 && SUPERCONTENTS_SOLID == 1 && RAND_MAX == 2147483647, "numbers crates/xrs/src/lightgen relies on");

void xrs_lightgen(const xrs_lightgen_env_t *env, model_t *model);
void xrs_lightgen_lightpoint(const xrs_lightgen_env_t *env, model_t *model, const float *pos, float *ambient, float *diffuse, float *lightdir);

#endif
