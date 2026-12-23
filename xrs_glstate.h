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
// xonotic-rs: crates/xrs/src/glstate, called by gl_backend.c and gl_textures.c.
// Include after quakedef.h, only with XRS_RUST.

#ifndef XRS_GLSTATE_H
#define XRS_GLSTATE_H

#ifdef USE_GLES2
#error "crates/xrs/src/glstate has only the texture formats of desktop GL"
#endif

#define XRS_GLSTATE_LAYOUT(cond) _Static_assert(sizeof(void *) != 8 || (cond), "layout crates/xrs/src/glstate relies on")

// arrays.rs

/// the arguments of the last qglVertexAttribPointer of an array (0 components: none)
typedef struct xrs_glarray_s
{
	const void *pointer; // offset in the buffer object, or the client's pointer without one
	int bufferobject;
	int gltype; // with the flag 0x80000000 for unnormalized
	int stride;
	int components;
}
xrs_glarray_t;

/// a unit has at most one texture bound, on the target of its type
typedef struct xrs_gltexunit_s
{
	rtexture_t *texture;
	int target;
	int texnum;
}
xrs_gltexunit_t;

#define XRS_NUM_GLARRAYS 10
XRS_GLSTATE_LAYOUT(sizeof(xrs_glarray_t) == 24 && sizeof(xrs_gltexunit_t) == 16);
XRS_GLSTATE_LAYOUT(sizeof(r_meshbuffer_t) == 168 && offsetof(r_meshbuffer_t, bufferobject) == 0);
_Static_assert(GLSLATTRIB_POSITION == 0 && GLSLATTRIB_COLOR == 1 && GLSLATTRIB_TEXCOORD0 == 2 && GLSLATTRIB_TEXCOORD7 == 9 && MAX_TEXTUREUNITS == 32 && R_BUFFERDATA_VERTEX == 0, "constants crates/xrs/src/glstate relies on");

// gl is gl_backend.c's gl_state
void xrs_gl_setarray(void *gl, unsigned int i, int components, int gltype, int stride, int bufferobject, const void *pointer);
void xrs_gl_preparevertices_vertex3f(void *gl, int numvertices, const float *vertex3f, const r_meshbuffer_t *vertexbuffer, int bufferoffset);
void xrs_gl_preparevertices_generic(void *gl, int numvertices, const float *vertex3f, const float *color4f, const float *texcoord2f);
void xrs_gl_preparevertices_mesh(void *gl, int numvertices, const float *vertex3f, const float *svector3f, const float *tvector3f, const float *normal3f, const float *color4f, const float *texcoordtexture2f, const float *texcoordlightmap2f);
void xrs_gl_forgetbuffer(void *gl, int bufferobject);
void xrs_gl_texbind(void *gl, unsigned int unit, int target, int texnum);
int xrs_gl_badelement3i(const int *elements, int numelements, int firstvertex, int numvertices);
int xrs_gl_badelement3s(const unsigned short *elements, int numelements, int firstvertex, int numvertices);

// viewport.rs
XRS_GLSTATE_LAYOUT(sizeof(matrix4x4_t) == 64 && sizeof(r_viewport_t) == 228 && offsetof(r_viewport_t, viewmatrix) == 64 && offsetof(r_viewport_t, projectmatrix) == 128);
XRS_GLSTATE_LAYOUT(offsetof(r_viewport_t, x) == 192 && offsetof(r_viewport_t, z) == 200 && offsetof(r_viewport_t, width) == 204 && offsetof(r_viewport_t, depth) == 212 && offsetof(r_viewport_t, type) == 216 && offsetof(r_viewport_t, screentodepth) == 220);
_Static_assert(R_VIEWPORTTYPE_ORTHO == 0 && R_VIEWPORTTYPE_PERSPECTIVE == 1 && R_VIEWPORTTYPE_PERSPECTIVE_INFINITEFARCLIP == 2 && R_VIEWPORTTYPE_PERSPECTIVECUBESIDE == 3, "constants crates/xrs/src/glstate relies on");
void xrs_viewport_transformtoscreen(const r_viewport_t *v, const float *in, float *out);
void xrs_viewport_initortho(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float x1, float y1, float x2, float y2, float nearclip, float farclip, const float *nearplane);
void xrs_viewport_initortho3d(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float frustumx, float frustumy, float nearclip, float farclip, const float *nearplane, bool flipped);
void xrs_viewport_initperspective(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float frustumx, float frustumy, float nearclip, float farclip, const float *nearplane, bool flipped);
void xrs_viewport_initperspectiveinfinite(r_viewport_t *v, const matrix4x4_t *cameramatrix, int x, int y, int width, int height, float frustumx, float frustumy, float nearclip, const float *nearplane, bool flipped);
void xrs_viewport_initcubesideview(r_viewport_t *v, const matrix4x4_t *cameramatrix, const float *side, int size, float nearclip, float farclip, const float *nearplane);
void xrs_viewport_initrectsideview(r_viewport_t *v, const matrix4x4_t *cameramatrix, const float *side, int x, int y, int size, int border, float nearclip, float farclip, const float *nearplane);

// textype.rs; the layouts of textypeinfo_t and gltexture_t are checked in gl_textures.c
struct textypeinfo_s;
struct gltexture_s;
typedef struct xrs_texlimits_s
{
	int maxsize[3]; // 2D, 3D, cubemap
	int gl_max_size;
}
xrs_texlimits_t;
typedef struct xrs_texpicmip_s
{
	int gl_picmip, r_picmipworld, gl_picmip_world, r_picmipsprites, gl_picmip_sprites, gl_picmip_other;
}
xrs_texpicmip_t;
_Static_assert(TEXF_ALPHA == 0x1 && TEXF_MIPMAP == 0x2 && TEXF_RGBMULTIPLYBYALPHA == 0x4 && TEXF_FORCENEAREST == 0x40 && TEXF_FORCELINEAR == 0x80 && TEXF_PICMIP == 0x100 && TEXF_COMPRESS == 0x200 && TEXF_ISWORLD == 0x4000 && TEXF_ISSPRITE == 0x8000, "constants crates/xrs/src/glstate relies on");
_Static_assert(TEXTYPE_PALETTE == 1 && TEXTYPE_RGBA == 2 && TEXTYPE_BGRA == 3 && TEXTYPE_ALPHA == 4 && TEXTYPE_DXT1 == 5 && TEXTYPE_DXT1A == 6 && TEXTYPE_DXT3 == 7 && TEXTYPE_DXT5 == 8, "constants crates/xrs/src/glstate relies on");
_Static_assert(TEXTYPE_SRGB_PALETTE == 10 && TEXTYPE_SRGB_RGBA == 11 && TEXTYPE_SRGB_BGRA == 12 && TEXTYPE_SRGB_DXT1 == 13 && TEXTYPE_SRGB_DXT1A == 14 && TEXTYPE_SRGB_DXT3 == 15 && TEXTYPE_SRGB_DXT5 == 16 && TEXTYPE_COLORBUFFER == 17 && TEXTYPE_SHADOWMAP24_RAW == 26, "constants crates/xrs/src/glstate relies on");
const struct textypeinfo_s *xrs_tex_typeinfo(int textype, int flags, bool s3tc);
void xrs_tex_link(struct gltexture_s **head, struct gltexture_s *glt);
bool xrs_tex_unlink(struct gltexture_s *glt);
void xrs_tex_imagesize(const xrs_texlimits_t *l, int texturetype, int flags, int miplevel, int width, int height, int depth, int *out);
int xrs_tex_texeldatasize(const xrs_texlimits_t *l, const struct gltexture_s *glt);
bool xrs_tex_validsize(int width, int height, int depth, int sides, int bytesperpixel);
int xrs_tex_picmip(const xrs_texpicmip_t *p, int flags);
void xrs_tex_filters(int flags, bool force, int min, int mag, int *out);

// upload.rs
typedef struct xrs_texupload_s
{
	void (*grow)(int size); // makes both buffers at least this big
	void (*image)(struct gltexture_s *glt, int side, int level, int width, int height, int depth, const void *pixels);
	unsigned char *const *resizebuffer;
	unsigned char *const *colorconvertbuffer;
	int lerp;
}
xrs_texupload_t;
bool xrs_tex_uploadfull(const xrs_texupload_t *up, struct gltexture_s *glt, const unsigned char *data, size_t datasize);
void xrs_tex_palettetorgba(const unsigned char *data, unsigned char *out, int pixels, const unsigned int *palette);
bool xrs_tex_hasalpha(const unsigned char *data, int size);
bool xrs_tex_hasalpha_palette(const unsigned char *data, int size, const unsigned int *palette);
bool xrs_tex_store(struct gltexture_s *glt, const unsigned char *data, int x, int y, int z, int width, int height, int depth, int combine);
int xrs_tex_takechanges(struct gltexture_s *glt, int *rows);

// dds.rs
enum
{
	XRS_DDS_OK,
	XRS_DDS_NOTDDS,
	XRS_DDS_INVALID_BGRA,
	XRS_DDS_INVALID_DXT1,
	XRS_DDS_INVALID_DXT3,
	XRS_DDS_INVALID_DXT5,
	XRS_DDS_UNKNOWNFORMAT,
	XRS_DDS_UNSUPPORTED // by the driver, and not to be decoded
};
typedef struct xrs_ddslevel_s
{
	int offset, size, width, height;
}
xrs_ddslevel_t;
typedef struct xrs_dds_s
{
	// what is wanted
	int flags; // changed to what the texture has
	int miplevel;
	int alphamode, swdecode;
	bool s3tc, srgbsupported;
	bool srgb, wantavgcolor;
	// what the file has
	int error;
	int unexpected; // digit of the fourcc if its alpha is not (un)premultiplied as asked for
	bool degraded;
	bool mipcomplete;
	int textype;
	int bytesperblock;
	int datasize;
	int miplevels;
	int width, height;
	float avgcolor[4];
	int numlevels;
	xrs_ddslevel_t levels[32];
}
xrs_dds_t;
void xrs_dds_load(xrs_dds_t *d, unsigned char *file, int64_t filesize);
int xrs_dds_layout(int width, int height, bool mipmap, int bytesperblock, xrs_ddslevel_t *levels, int *numlevels);
void xrs_dds_header(unsigned char *dds, const xrs_ddslevel_t *first, int numlevels, const char *fourcc, bool hasalpha);

#endif
