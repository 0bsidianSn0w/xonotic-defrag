// xonotic-rs: what r_sprites.c, r_explosion.c, r_sky.c, view.c, cl_screen.c, cap_avi.c and cap_ogg.c share with the
// Rust in crates/xrs/src/screen/ (only with XRS_RUST)
#ifndef XRS_SCREEN_H
#define XRS_SCREEN_H

/// the view and cvars of r_sprites.c (Env in screen/sprite.rs)
typedef struct xrs_sprite_env_s
{
	const r_refdef_view_t *view;
	const cvar_t *conwidth, *conheight, *label_scale, *label_roundtopixels, *track, *track_flags, *track_scalew, *track_scaleh;
	const cvar_t *overhead_perspective, *overhead_pushback, *overhead_scalex, *overhead_scaley;
}
xrs_sprite_env_t;
/// where a sprite is and which way it faces (Placed)
typedef struct xrs_sprite_s
{
	vec3_t origin, left, up;
	int edge;
	float angle;
}
xrs_sprite_t;
void xrs_sprite_place(const xrs_sprite_env_t *env, const matrix4x4_t *matrix, int type, float scale, xrs_sprite_t *out);
void xrs_sprite_rotate(const xrs_sprite_env_t *env, const mspriteframe_t *frame, xrs_sprite_t *sprite);

/// the sphere all explosions start as (Shape in screen/explosion.rs)
typedef struct xrs_explosion_shape_s
{
	float texcoord[81][2];
	vec3_t point[81];
	int noiseindex[81];
	unsigned short tris[128][3];
}
xrs_explosion_shape_t;
typedef struct xrs_explosion_cvars_s
{
	const cvar_t *lifetime, *alpha_start, *alpha_end, *size_start, *size_end;
}
xrs_explosion_cvars_t;
struct explosion_s;
typedef void (*xrs_explosion_trace_t)(const float *start, const float *end, double end_and_fraction[4], float normal[3]);
void xrs_explosion_shape(xrs_explosion_shape_t *shape);
void xrs_explosion_texture(const unsigned char noise[3][128*128], unsigned char data[128][128][4]);
void xrs_explosion_new(struct explosion_s *e, int index, const float *org, double time, qbool clipping, const xrs_explosion_cvars_t *cvars, const xrs_explosion_shape_t *shape, const unsigned char noise[64], xrs_explosion_trace_t trace);
void xrs_explosion_move(struct explosion_s *e, double time, xrs_explosion_trace_t trace);

void xrs_sky_sphere(float *vertex3f, float *texcoord2f, int *element3i, unsigned short *element3s);
int xrs_sky_sides(const r_refdef_view_t *view);

/// the cvars of v_isometric (Isometric in screen/isometric.rs)
typedef struct xrs_isometric_s
{
	float axes[3][3], offset[3], angles[3], relative[3], verticalfov;
	qbool locked, culling;
}
xrs_isometric_t;
void xrs_screen_isometric(r_refdef_view_t *view, const xrs_isometric_t *iso, float viewzoom, float pixelheight, float scale_x, float scale_y);

/// what the size of the view depends on (Size in screen/frame.rs)
typedef struct xrs_screen_size_s
{
	int width, height, stereo;
	qbool second;
	float viewsize, letterbox, pixelheight, fov, viewzoom, scale_x, scale_y;
}
xrs_screen_size_t;
typedef struct xrs_screen_minfps_s
{
	float fps, fade, qualitymax, qualitymin, multiply, hysteresis, stepmax;
}
xrs_screen_minfps_t;
void xrs_screen_view(r_refdef_view_t *view, const xrs_screen_size_t *size);
void xrs_screen_quality(double *quality, double *drawtime, double delta, const xrs_screen_minfps_t *cvars);
void xrs_screen_rainbow(double time, unsigned char pants[3], unsigned char shirt[3]);

/// where and how to draw net_graph (Graph in screen/netgraph.rs)
typedef struct xrs_netgraph_s
{
	void (*line)(float width, float x1, float y1, float x2, float y2, float r, float g, float b, float alpha, int flags);
	float (*string)(float x, float y, const char *text, size_t maxlen, float scalex, float scaley, float basered, float basegreen, float baseblue, float basealpha, int flags, int *outcolor, qbool ignorecolorcodes, const dp_font_t *fnt);
	const dp_font_t *font;
	const char *label;
	double realtime;
	int x, y, width, height;
	float scale;
	int limit;
	float textsize;
}
xrs_netgraph_t;
void xrs_screen_netgraph(const xrs_netgraph_t *graph, const netgraphitem_t *items);

int xrs_screen_lines(const char *text);
void xrs_screen_unescape(char *text);
void xrs_screen_center(const char *text, int lines, int remaining, int conwidth, int conheight, float (*string)(float x, float y, const char *text, size_t maxlen, float scalex, float scaley, float basered, float basegreen, float baseblue, float basealpha, int flags, int *outcolor, qbool ignorecolorcodes, const dp_font_t *fnt), float (*textwidth)(const char *text, size_t maxlen, float w, float h, qbool ignorecolorcodes, const dp_font_t *fnt), const dp_font_t *font);
/// parts are the last three members of loadingscreenstack_t
void xrs_loading_push(const float *parent, float len_in_parent, float *part);
void xrs_loading_pop(float *parent, const float *part);
void xrs_loading_picture(float vertex3f[12], float width, float height, float scale, float unit_x, float unit_y, int limit, int conwidth, int conheight);

void xrs_shot_gamma(unsigned char *pixels_bgra, size_t numpixels, const unsigned short ramp[256], float gammaboost);
void xrs_capture_tables(unsigned short *ramps, float gammaboost, short scale[3][3][256], unsigned char normalize[3][256]);
void xrs_capture_yuv(const unsigned char *pixels_bgra, int width, int height, const short scale[3][3][256], const unsigned char normalize[3][256], unsigned char *y, ptrdiff_t y_stride, unsigned char *cb, unsigned char *cr, ptrdiff_t c_stride);

_Static_assert(sizeof(xrs_sprite_t) == 44 && sizeof(xrs_isometric_t) == 80 && sizeof(xrs_screen_size_t) == 44 && sizeof(netgraphitem_t) == 32, "layout crates/xrs/src/screen relies on");
_Static_assert(offsetof(netgraphitem_t, reliablebytes) == 8 && offsetof(netgraphitem_t, unreliablebytes) == 12 && offsetof(netgraphitem_t, ackbytes) == 16 && offsetof(netgraphitem_t, cleartime) == 24, "layout crates/xrs/src/screen relies on");
_Static_assert(sizeof(mspriteframe_t) == 16 && offsetof(mspriteframe_t, up) == 0 && offsetof(mspriteframe_t, down) == 4 && offsetof(mspriteframe_t, left) == 8 && offsetof(mspriteframe_t, right) == 12, "layout crates/xrs/src/screen relies on");
_Static_assert(offsetof(r_refdef_view_t, origin) == 128 && offsetof(r_refdef_view_t, frustum) == 192 && offsetof(r_refdef_view_t, frustum_x) == 364 && offsetof(r_refdef_view_t, useperspective) == 420 && offsetof(r_refdef_view_t, ortho_x) == 428 && offsetof(r_refdef_view_t, x) == 436 && offsetof(r_refdef_view_t, viewport) == 460, "layout crates/xrs/src/screen relies on");
_Static_assert(sizeof(cvar_t) == 128 && offsetof(cvar_t, integer) == 32 && offsetof(cvar_t, value) == 36, "layout crates/xrs/src/screen relies on");
_Static_assert(SPR_VP_PARALLEL_UPRIGHT == 0 && SPR_FACING_UPRIGHT == 1 && SPR_VP_PARALLEL == 2 && SPR_ORIENTED == 3 && SPR_VP_PARALLEL_ORIENTED == 4 && SPR_LABEL == 5 && SPR_LABEL_SCALE == 6 && SPR_OVERHEAD == 7, "constants crates/xrs/src/screen relies on");
_Static_assert(NETGRAPH_PACKETS == 256 && NETGRAPH_LOSTPACKET == -1 && NETGRAPH_CHOKEDPACKET == -2, "constants crates/xrs/src/screen relies on");

#endif
