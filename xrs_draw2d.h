// xonotic-rs: what gl_draw.c and sbar.c share with the Rust in crates/xrs/src/draw2d/ (only with XRS_RUST)
#ifndef XRS_DRAW2D_H
#define XRS_DRAW2D_H

/// state and functions of gl_draw.c that the Rust uses (Env in draw2d/pics.rs)
typedef struct xrs_draw2d_env_s
{
	cachepic_t *(*hash)[CACHEPICHASHSIZE];
	cachepic_t *pics;
	int *numpics;
	int *frame;
	const int *texturecompression_2d, *texturecompression, *nearest_2d;
	void (*con_printf)(const char *fmt, ...);
	void (*con_dprintf)(const char *fmt, ...);
	size_t (*copy)(char *dst, const char *src, size_t dsize, const char *func, unsigned line);
	void (*mark_used)(skinframe_t *skinframe);
	void (*purge)(skinframe_t *skinframe);
	skinframe_t *(*load)(const char *name, int textureflags, qbool complain, qbool fallbacknotexture);
	skinframe_t *(*reload)(skinframe_t *skinframe, const char *name, int textureflags, qbool complain, qbool fallbacknotexture);
	int (*texture_width)(rtexture_t *rt);
	int (*texture_height)(rtexture_t *rt);
	qbool (*stock_size)(const char *name, int *returnwidth, int *returnheight);
	void (*update)(cachepic_t *pic, unsigned char *pixels_bgra, int width, int height);
	skinframe_t *(*load_pixels)(const char *name, int texflags, unsigned char *pixels_bgra, int width, int height);
	texture_t *(*get_texture)(model_t *mod, const char *name, int defaultdrawflags, int defaulttexflags, int defaultmaterialflags);
	msurface_t *(*add_surface)(model_t *mod, texture_t *tex, qbool batchwithprevioussurface);
}
xrs_draw2d_env_t;
extern const xrs_draw2d_env_t xrs_draw2d_env;

cachepic_t *xrs_draw2d_cachepic(const char *path, unsigned int cachepicflags);
cachepic_t *xrs_draw2d_newpic(const char *picname, int width, int height, unsigned char *pixels_bgra, int texflags);
void xrs_draw2d_freepic(const char *picname);
rtexture_t *xrs_draw2d_texture(cachepic_t *pic);
qbool xrs_draw2d_isloaded(cachepic_t *pic);
void xrs_draw2d_frame(double *nextpurgetime, double realtime);
void xrs_draw2d_newmap(void);
void xrs_draw2d_clear(void);

void xrs_draw2d_pic(model_t *mod, float x, float y, cachepic_t *pic, float width, float height, float r, float g, float b, float a, int flags);
void xrs_draw2d_fill(model_t *mod, float x, float y, float width, float height, float r, float g, float b, float a, int flags);
void xrs_draw2d_rotpic(model_t *mod, float x, float y, cachepic_t *pic, float width, float height, float org_x, float org_y, float angle, float r, float g, float b, float a, int flags);
void xrs_draw2d_superpic(model_t *mod, float x, float y, cachepic_t *pic, float width, float height, const float corners[4][6], int flags);
void xrs_draw2d_line(model_t *mod, float half_x, float half_y, float x1, float y1, float x2, float y2, float r, float g, float b, float a);

/// the fonts and what loading them needs (FontEnv in draw2d/fonts.rs)
typedef struct xrs_fontenv_s
{
	dp_fonts_t *fonts;
	rtexturepool_t *const *texturepool;
	unsigned int *generation;
	int *con_linewidth;
	char *com_token;
	unsigned *com_token_len;
	const int *nearest_conchars, *always_reload, *developer_font, *antialias, *hinting;
	const float *outline, *blur, *shadow[3];
	qbool (*load)(const char *name, dp_font_t *font);
	struct ft2_font_map_s *(*map)(struct ft2_font_s *font, int index);
	float (*snap)(float val, float snapwidth);
	void (*unload)(struct ft2_font_s *font);
	char *(*load_file)(const char *filename);
	void (*free)(void *data);
	void (*grow)(void);
}
xrs_fontenv_t;
extern const xrs_fontenv_t xrs_draw2d_fontenv;

void xrs_draw2d_loadfont(qbool override, const char *name, dp_font_t *fnt, float scale, float voffset);
dp_font_t *xrs_draw2d_findfont(const char *title, qbool allocate_new);
void xrs_draw2d_loadfont_f(int argc, const char *const *argv, const char *cmdline);
void xrs_draw2d_namefonts(void);
void xrs_draw2d_loadfonts(void);

/// state of sbar.c and the functions the Rust draws with (Env in draw2d/hud.rs)
typedef struct xrs_sbar_env_s
{
	client_state_t *cl;
	const gamemode_t *gamemode;
	const protocolversion_t *protocol;
	const int *teamplay;
	const cvar_t *conwidth, *conheight, *alpha_fg, *alpha_bg, *miniscoreboard_size, *scorerank, *gametime;
	int *x, *y;
	int (*fragsort)[MAX_SCOREBOARD];
	int *scoreboardlines;
	scoreboard_t (*teams)[MAX_SCOREBOARD];
	int (*teamsort)[MAX_SCOREBOARD];
	int *teamlines;
	unsigned char (*pants)[16][3];
	unsigned char (*shirt)[16][3];
	dp_font_t *const *fonts;
	cachepic_t *(*nums)[2][11];
	cachepic_t *(*weapons)[7][9];
	cachepic_t *(*items)[32];
	cachepic_t *(*sigil)[4];
	cachepic_t *(*faces)[5][2];
	cachepic_t **face_invis, **face_quad, **face_invuln, **face_invis_invuln;
	cachepic_t **ibar, **colon, **ranking;
	cachepic_t *(*rogue_invbar)[2];
	cachepic_t *(*rogue_weapons)[5];
	cachepic_t *(*rogue_items)[2];
	cachepic_t **rogue_teambord;
	cachepic_t *(*hipnotic_weapons)[7][5];
	cachepic_t *(*hipnotic_items)[2];
	int (*hipnotic_bits)[4];
	void (*pic)(float x, float y, cachepic_t *pic, float width, float height, float red, float green, float blue, float alpha, int flags);
	void (*fill)(float x, float y, float width, float height, float red, float green, float blue, float alpha, int flags);
	void (*superpic)(float x, float y, cachepic_t *pic, float width, float height, float s1, float t1, float r1, float g1, float b1, float a1, float s2, float t2, float r2, float g2, float b2, float a2, float s3, float t3, float r3, float g3, float b3, float a3, float s4, float t4, float r4, float g4, float b4, float a4, int flags);
	float (*string)(float x, float y, const char *text, size_t maxlen, float scalex, float scaley, float basered, float basegreen, float baseblue, float basealpha, int flags, int *outcolor, qbool ignorecolorcodes, const dp_font_t *fnt);
	float (*text_width)(const char *text, size_t maxlen, float w, float h, qbool ignorecolorcodes, const dp_font_t *fnt);
	qbool (*is_loaded)(cachepic_t *pic);
	int (*print)(char *buffer, size_t buffersize, const char *format, ...);
}
xrs_sbar_env_t;
extern const xrs_sbar_env_t xrs_sbar_env;

/// what Sbar_ShowFPS shows (Info in draw2d/info.rs)
typedef struct xrs_sbar_topspeed_s
{
	double speed[2];
	long long time[2], shown;
}
xrs_sbar_topspeed_t;
typedef struct xrs_sbar_info_s
{
	xrs_sbar_topspeed_t *top;
	qbool *force;
	long long now;
	double framerate, td_time, td_minfps, td_avgfps, td_maxfps;
	const char *time_text, *date_text, *texture_text, *entity_text;
	int showfps, showblur, showsound, showspeed, showtopspeed, info_pos;
	float speed_factor, blur, velocity[3];
	int sound[3];
	int timedemo, td_frames, td_avgcount;
}
xrs_sbar_info_t;

void xrs_sbar_drawnum(int x, int y, int num, int digits, int color);
void xrs_sbar_drawxnum(int x, int y, int num, int digits, int lettersize, float r, float g, float b, float a, int flags);
void xrs_sbar_inventory(void);
void xrs_sbar_frags(void);
void xrs_sbar_face(int bar_top);
void xrs_sbar_solo(void);
void xrs_sbar_gauge(float x, float y, cachepic_t *pic, float width, float height, float rangey, float rangeheight, float c1, float c2, const float colors[3][4], int drawflags);
void xrs_sbar_score(int margin);
void xrs_sbar_sortfrags(void);
void xrs_sbar_scoreboard(int ranking_width);
void xrs_sbar_miniscoreboard(int x, int y);
void xrs_sbar_showfps(const xrs_sbar_info_t *info);

#endif
