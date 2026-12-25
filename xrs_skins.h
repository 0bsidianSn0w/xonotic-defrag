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
// xonotic-rs: crates/xrs/src/skins, skins and sprites of model_alias.c and model_sprite.c.
// Include after quakedef.h, image.h and r_shadow.h, only with XRS_RUST.

#ifndef XRS_SKINS_H
#define XRS_SKINS_H

/// The engine variables and functions the Rust side uses: Env in skins/env.rs, in the same order.
typedef struct xrs_skins_env_s
{
	const cactive_t *clientstate;
	// cvars
	const int *developer_extra;
	const int *r_mipskins;
	const int *r_fullbrights;
	const int *r_mipsprites;
	const int *texturecompression;
	const int *texturecompression_sprites;
	const unsigned int *palette;
	// memory and text
	void *(*alloc)(mempool_t *pool, size_t size);
	void (*free)(void *data);
	void (*printf)(const char *fmt, ...);
	void (*dprintf)(const char *fmt, ...);
	void (*error)(const char *fmt, ...);
	int (*formatted)(char *buffer, size_t buffersize, const char *format, ...);
	void (*truncated)(const char *func, size_t dsize, const char *dst);
	void (*stripextension)(const char *in, char *out, size_t size_out);
	// materials
	skinfile_t *(*loadskinfiles)(void);
	void (*freeskinfiles)(skinfile_t *skinfile);
	qbool (*loadtexture)(mempool_t *mempool, const char *modelname, texture_t *texture, const char *name, qbool warnmissing, qbool fallback, int defaulttexflags, int defaultmaterialflags);
	void (*loadmaterial)(mempool_t *mempool, texture_t *texture, const char *name, int supercontents, int materialflags, skinframe_t *skinframe);
	texture_shaderpass_t *(*createpass)(mempool_t *mempool, skinframe_t *skinframe);
	// images
	skinframe_t *(*loadexternal)(const char *name, int textureflags, qbool complain, qbool fallbacknotexture);
	skinframe_t *(*loadmissing)(void);
	skinframe_t *(*loadquake)(const char *name, int textureflags, int loadpantsandshirt, int loadglowtexture, const unsigned char *skindata, int width, int height);
	skinframe_t *(*loadbgra)(const char *name, int textureflags, const unsigned char *skindata, int width, int height, int comparewidth, int compareheight, int comparecrc, qbool sRGB);
	void (*copy8bit)(const unsigned char *in, unsigned char *out, int pixels, const unsigned int *pal);
	void (*drawsprite)(entity_render_t *ent);
}
xrs_skins_env_t;

_Static_assert(sizeof(void *) != 8 || (sizeof(xrs_skins_env_t) == 27 * 8 && sizeof(model_t) == 3272 && sizeof(texture_t) == 1096 && sizeof(animscene_t) == 48 && sizeof(skinfileitem_t) == 264), "layout crates/xrs/src/skins relies on");
_Static_assert(TEXF_ALPHA == 0x1 && TEXF_MIPMAP == 0x2 && TEXF_CLAMP == 0x20 && TEXF_PICMIP == 0x100 && TEXF_COMPRESS == 0x200 && TEXF_ISSPRITE == 0x8000, "numbers crates/xrs/src/skins relies on");
_Static_assert(SUPERCONTENTS_SOLID == 0x1 && SUPERCONTENTS_OPAQUE == 0x1000 && ca_dedicated == 1 && MAX_QPATH == 128 && sizeof(cactive_t) == 4, "numbers crates/xrs/src/skins relies on");

/// in model_alias.c
extern const xrs_skins_env_t xrs_skins_env;

// alias.rs, mdl.rs; false if the file is broken
void xrs_skins_build(const xrs_skins_env_t *env, const model_t *model, texture_t *skin, const skinfile_t *skinfile, const char *meshname, const char *shadername);
bool xrs_skins_md2(const xrs_skins_env_t *env, model_t *model, const void *buffer, const void *bufferend, int offset);
bool xrs_skins_mdl(const xrs_skins_env_t *env, model_t *model, const unsigned char *skins, const void *bufferend, int count, int width, int height);
// sprite.rs
void xrs_skins_idsp(const xrs_skins_env_t *env, model_t *model, const void *buffer, const void *bufferend);
void xrs_skins_ids2(const xrs_skins_env_t *env, model_t *model, const void *buffer, const void *bufferend);

#endif
