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
// xonotic-rs: crates/xrs/src/glstate and backend, called by gl_backend.c and gl_textures.c.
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

// backend.rs: everything else of gl_backend.c that calls GL

/// the functions of GL it uses, as in GlFunctions in backend/gl.rs. The last 4 may be missing.
#define XRS_GLFUNCTIONS(X) \
	X(AttachShader) X(BindAttribLocation) X(BindFragDataLocation) X(BindFramebuffer) X(BindRenderbuffer) \
	X(BlendEquation) X(BlendFunc) X(BlitFramebuffer) X(BufferData) X(BufferSubData) X(CheckFramebufferStatus) X(Clear) \
	X(ClearColor) X(ClearDepth) X(ClearStencil) X(ClientWaitSync) X(ColorMask) X(CompileShader) X(CompressedTexImage2D) \
	X(CopyTexSubImage2D) X(CreateProgram) X(CreateShader) X(CullFace) X(DeleteBuffers) X(DeleteFramebuffers) \
	X(DeleteProgram) X(DeleteRenderbuffers) X(DeleteShader) X(DeleteSync) X(DeleteTextures) X(DepthFunc) X(DepthMask) \
	X(DepthRange) X(Disable) X(DrawArrays) X(DrawBuffer) X(DrawBuffers) X(Enable) X(FenceSync) X(Finish) \
	X(FramebufferRenderbuffer) X(FramebufferTexture2D) X(GenBuffers) X(GenFramebuffers) X(GenRenderbuffers) \
	X(GenTextures) X(GetCompressedTexImage) X(GetError) X(GetProgramInfoLog) X(GetProgramiv) X(GetShaderInfoLog) \
	X(GetShaderiv) X(GetTexImage) X(Hint) X(LinkProgram) X(MapBuffer) X(PixelStorei) X(PolygonOffset) X(ReadBuffer) \
	X(ReadPixels) X(RenderbufferStorage) X(Scissor) X(ShaderSource) X(StencilFunc) X(StencilMask) X(StencilOp) \
	X(TexImage2D) X(TexImage3D) X(TexParameteri) X(TexSubImage2D) X(UnmapBuffer) X(Viewport) X(BlendFuncSeparate) \
	X(BufferStorage) X(GetTexLevelParameteriv) X(MapBufferRange)
typedef struct xrs_glfns_s
{
#define X(name) __typeof__(qgl##name) name;
	XRS_GLFUNCTIONS(X)
#undef X
}
xrs_glfns_t;

/// Raster in backend/state.rs
typedef struct xrs_glraster_s
{
	int cullface;
	int cullfaceenable;
	int blendfunc1; // what the engine asked for
	int blendfunc2;
	int glblendfunc1; // what GL has: set only when blending is on
	int glblendfunc2;
	int blendequation;
	int colormask; // stored as bottom 4 bits: r g b a (3 2 1 0 order)
	int depthtest;
	int depthfunc;
	int scissortest;
	float depthrange[2];
	float polygonoffset[2];
	bool blend;
	GLboolean depthmask;
	bool alphatocoverage;
	bool viewportknown;
	int viewport[4];
	int scissor[4];
	bool scissorknown;
	bool clearcolorknown;
	bool cleardepthknown;
	bool clearstencilknown;
	float clearcolor[4];
	float cleardepth;
	int clearstencil;
	int uniformbufferobject;
	int framebufferobject;
	int defaultframebufferobject; // deal with platforms that use a non-zero default fbo
}
xrs_glraster_t;
XRS_GLSTATE_LAYOUT(sizeof(xrs_glraster_t) == 136 && offsetof(xrs_glraster_t, blend) == 60 && offsetof(xrs_glraster_t, viewport) == 64 && offsetof(xrs_glraster_t, scissorknown) == 96 && offsetof(xrs_glraster_t, defaultframebufferobject) == 132);

/// what it needs of the engine, GlEnv in backend/gl.rs
typedef struct xrs_glenv_s
{
	void (*printf)(const char *fmt, ...);
	void (*dprintf)(const char *fmt, ...);
	const int *developer;
	const int *developer_extra;
	r_meshbuffer_t *(*alloc_buffer)(void);
	void (*free_buffer)(r_meshbuffer_t *buffer);
	size_t (*buffer_range)(void);
	r_meshbuffer_t *(*buffer_at)(size_t i); // may be NULL
}
xrs_glenv_t;

_Static_assert(R_BUFFERDATA_INDEX16 == 1 && R_BUFFERDATA_INDEX32 == 2 && R_BUFFERDATA_UNIFORM == 3 && R_BUFFERDATA_COUNT == 4 && MAX_INPUTLINE == 16384, "constants crates/xrs/src/backend relies on");
_Static_assert(r_stat_draws == 15 && r_stat_draws_vertices == 16 && r_stat_draws_elements == 17 && r_stat_indexbufferuploadcount == 38 && r_stat_indexbufferuploadsize == 39 && r_stat_vertexbufferuploadcount == 40 && r_stat_vertexbufferuploadsize == 41, "statistics crates/xrs/src/backend relies on");
XRS_GLSTATE_LAYOUT(offsetof(r_meshbuffer_t, size) == 16 && offsetof(r_meshbuffer_t, isindexbuffer) == 24 && offsetof(r_meshbuffer_t, isuniformbuffer) == 25 && offsetof(r_meshbuffer_t, isdynamic) == 26 && offsetof(r_meshbuffer_t, isindex16) == 27 && offsetof(r_meshbuffer_t, mapped) == 32 && offsetof(r_meshbuffer_t, name) == 40);

// state.rs
void xrs_gl_resetstate(void *gl);
void xrs_gl_blendfunc(void *gl, int src, int dst);
void xrs_gl_blendequation(void *gl, bool subtract);
void xrs_gl_depthmask(void *gl, int state);
void xrs_gl_depthtest(void *gl, int state);
void xrs_gl_depthfunc(void *gl, int state);
void xrs_gl_depthrange(void *gl, float nearfrac, float farfrac);
void xrs_gl_polygonoffset(void *gl, float planeoffset, float depthoffset);
void xrs_gl_stencil(void *gl, bool enable, int writemask, int fail, int zfail, int zpass, int compare, int comparereference, int comparemask);
void xrs_gl_mirror(void *gl);
void xrs_gl_cullface(void *gl, int state, bool mirrored);
void xrs_gl_alphatocoverage(void *gl, bool state);
void xrs_gl_colormask(void *gl, int state);
void xrs_gl_color(void *gl, float r, float g, float b, float a);
void xrs_gl_viewport(void *gl, int x, int y, int width, int height);
void xrs_gl_scissor(void *gl, int x, int y, int width, int height);
void xrs_gl_scissortest(void *gl, int state);
void xrs_gl_clear(void *gl, int mask, const float *color, float depth, int stencilvalue, bool stencil);
void xrs_gl_activetexture(void *gl, unsigned int unit);

// buffers.rs
r_meshbuffer_t *xrs_gl_createbuffer(void *gl, const void *data, size_t size, const char *name, bool index, bool uniform, bool dynamic, bool index16);
r_meshbuffer_t *xrs_gl_createstream(void *gl, size_t size, const char *name, bool index, bool uniform, bool index16);
void xrs_gl_updatebuffer(void *gl, r_meshbuffer_t *buffer, const void *data, size_t size, bool subdata, size_t offset);
void xrs_gl_destroybuffer(void *gl, r_meshbuffer_t *buffer);
void xrs_gl_listbuffers(const void *gl, bool printeach);

// draw.rs
void xrs_gl_draw(void *gl, int firstvertex, int numvertices, int firsttriangle, int numtriangles, const int *element3i, const r_meshbuffer_t *buffer3i, int offset3i, const unsigned short *element3s, const r_meshbuffer_t *buffer3s, int offset3s, bool visible, bool paranoid);

// targets.rs
void xrs_gl_setrendertargets(void *gl, int fbo);
int xrs_gl_createfbo(void *gl, rtexture_t *depth, rtexture_t *const *colors);
void xrs_gl_destroyfbo(void *gl, int fbo);
void xrs_gl_readpixels(const void *gl, int x, int y, int width, int height, void *out);
void xrs_gl_copytotexture(void *gl, int tx, int ty, int sx, int sy, int width, int height);
/// the parts of cls.capturevideo for the GPU
typedef struct xrs_glcapture_s
{
	GLuint *pbos;
	GLuint *pboindex;
	GLuint *fbo;
	GLuint *fbotex;
	int width, height;
	int screenwidth, screenheight;
	int framestepframe;
	void (*write)(int num, unsigned char *in);
}
xrs_glcapture_t;
XRS_GLSTATE_LAYOUT(sizeof(xrs_glcapture_t) == 64);
void xrs_gl_capture_begin(void *gl, const xrs_glcapture_t *c);
void xrs_gl_capture_frame(void *gl, const xrs_glcapture_t *c, int newframestepframenum);
void xrs_gl_capture_end(void *gl, const xrs_glcapture_t *c);

// shader.rs
typedef struct xrs_glstage_s
{
	int count;
	const char **strings;
}
xrs_glstage_t;
unsigned int xrs_gl_compileprogram(const void *gl, const xrs_glstage_t *stages);
void xrs_gl_freeprogram(const void *gl, unsigned int program);

// latency.rs
void xrs_gl_latency_reset(const void *gl);
void xrs_gl_latency_endframe(const void *gl);
void xrs_gl_latency_wait(const void *gl, int maxframelatency);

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

// the textures: glstate/textype.rs, upload.rs and dds.rs, and backend/pool.rs, textures.rs and ddsfile.rs.
// The layouts of textypeinfo_t, gltexture_t and gltexturepool_t are checked in gl_textures.c.
_Static_assert(TEXF_ALPHA == 0x1 && TEXF_MIPMAP == 0x2 && TEXF_CLAMP == 0x20 && TEXF_ALLOWUPDATES == 0x2000 && TEXF_RENDERTARGET == 0x10000 && TEXF_RGBMULTIPLYBYALPHA == 0x4 && TEXF_FORCENEAREST == 0x40 && TEXF_FORCELINEAR == 0x80 && TEXF_PICMIP == 0x100 && TEXF_COMPRESS == 0x200 && TEXF_ISWORLD == 0x4000 && TEXF_ISSPRITE == 0x8000, "constants crates/xrs/src/glstate relies on");
_Static_assert(TEXTYPE_PALETTE == 1 && TEXTYPE_RGBA == 2 && TEXTYPE_BGRA == 3 && TEXTYPE_ALPHA == 4 && TEXTYPE_DXT1 == 5 && TEXTYPE_DXT1A == 6 && TEXTYPE_DXT3 == 7 && TEXTYPE_DXT5 == 8, "constants crates/xrs/src/glstate relies on");
_Static_assert(TEXTYPE_SRGB_PALETTE == 10 && TEXTYPE_SRGB_RGBA == 11 && TEXTYPE_SRGB_BGRA == 12 && TEXTYPE_SRGB_DXT1 == 13 && TEXTYPE_SRGB_DXT1A == 14 && TEXTYPE_SRGB_DXT3 == 15 && TEXTYPE_SRGB_DXT5 == 16 && TEXTYPE_COLORBUFFER == 17 && TEXTYPE_COLORBUFFER32F == 19 && TEXTYPE_DEPTHBUFFER24STENCIL8 == 22 && TEXTYPE_SHADOWMAP16_COMP == 23 && TEXTYPE_SHADOWMAP24_RAW == 26, "constants crates/xrs/src/glstate relies on");
struct gltexture_s;
struct gltexturepool_s;

/// where the settings for the size of a texture are
typedef struct xrs_texlimits_s
{
	const unsigned int *maxsize[3]; // 2D, 3D, cubemap
	const int *gl_max_size;
}
xrs_texlimits_t;
typedef struct xrs_texpicmip_s
{
	const int *gl_picmip, *r_picmipworld, *gl_picmip_world, *r_picmipsprites, *gl_picmip_sprites, *gl_picmip_other;
}
xrs_texpicmip_t;

extern void *const xrs_gl_state; // gl_backend.c

/// what it needs of the engine, TexEnv in backend/pool.rs
typedef struct xrs_texenv_s
{
	void *const *gl; // xrs_gl_state
	void (*printf)(const char *fmt, ...);
	void (*dprintf)(const char *fmt, ...);
	void (*logprintf)(const char *logfilename, const char *fmt, ...);
	void (*host_error)(const char *fmt, ...);
	void (*sys_error)(const char *fmt, ...);
	void *(*alloc)(size_t size); // until r_textures_shutdown
	void *(*alloc_temp)(size_t size);
	void (*free)(void *data);
	struct gltexture_s *(*alloc_texture)(void);
	void (*free_texture)(struct gltexture_s *glt);
	void (*set_anisotropy)(int value);
	void (*keepalive)(void);
	unsigned char *(*load_file)(const char *filename, int64_t *size);
	int (*write_file)(const char *filename, const void *data, int64_t size);
	rtexture_t *const *white;
	const char *const *gl_version;
	xrs_texlimits_t limits;
	xrs_texpicmip_t picmip;
	const int *lerpimages;
	const int *anisotropy;
	const unsigned int *max_anisotropy;
	const int *compression;
	const int *dds_alphamode;
	const int *dds_logfailure;
	const int *dds_swdecode;
	const int *forcetextype;
	const bool *s3tc;
	const bool *srgb;
	const bool *filter_anisotropic;
	bool *filter_force;
	int *filter_min;
	int *filter_mag;
}
xrs_texenv_t;
XRS_GLSTATE_LAYOUT(sizeof(xrs_texenv_t) == 41 * 8);

/// Textures in backend/pool.rs
typedef struct xrs_texstate_s
{
	const xrs_texenv_t *env;
	struct gltexturepool_s *pools;
	unsigned char *buffers[2];
	int buffersize;
	int hint;
	int anisotropy;
	bool hadframe;
}
xrs_texstate_t;
XRS_GLSTATE_LAYOUT(sizeof(xrs_texstate_t) == 48);

void xrs_gl_unbindtexture(void *gl, int texnum); // arrays.rs
int xrs_tex_picmip(const xrs_texpicmip_t *p, int flags);

// pool.rs
void xrs_tex_start(xrs_texstate_t *tex);
void xrs_tex_stop(xrs_texstate_t *tex);
rtexturepool_t *xrs_tex_allocpool(xrs_texstate_t *tex);
void xrs_tex_freepool(xrs_texstate_t *tex, rtexturepool_t **pool);
void xrs_tex_free(xrs_texstate_t *tex, rtexture_t *rt);
void xrs_tex_mode(const xrs_texstate_t *tex, const char *mode, const char *force);
void xrs_tex_frame(xrs_texstate_t *tex);
void xrs_tex_stats(const xrs_texstate_t *tex, bool printeach, bool printpool, bool printtotal);

// textures.rs
rtexture_t *xrs_tex_load(xrs_texstate_t *tex, rtexturepool_t *pool, const char *identifier, int width, int height, int depth, int sides, int flags, int miplevel, int textype, int texturetype, const unsigned char *data, const unsigned int *palette);
rtexture_t *xrs_tex_renderbuffer(xrs_texstate_t *tex, rtexturepool_t *pool, const char *identifier, int width, int height, int textype);
void xrs_tex_update(xrs_texstate_t *tex, rtexture_t *rt, const unsigned char *data, int x, int y, int z, int width, int height, int depth, int combine);
int xrs_tex_get(xrs_texstate_t *tex, rtexture_t *rt);
void xrs_tex_clear(xrs_texstate_t *tex, rtexture_t *rt);

// ddsfile.rs
rtexture_t *xrs_tex_loaddds(xrs_texstate_t *tex, rtexturepool_t *pool, const char *filename, bool srgb, int flags, qbool *hasalpha, float *avgcolor, int miplevel, bool optional);
int xrs_tex_savedds(xrs_texstate_t *tex, const rtexture_t *rt, const char *filename, bool skipuncompressed, bool hasalpha);

#endif
