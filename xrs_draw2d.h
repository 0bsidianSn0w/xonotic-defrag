// xonotic-rs: what gl_draw.c and sbar.c share with the Rust in crates/xrs/src/draw2d/ (only with XRS_RUST)
#ifndef XRS_DRAW2D_H
#define XRS_DRAW2D_H

/// state and functions of gl_draw.c that the Rust uses (Env in draw2d/pics.rs)
typedef struct xrs_draw2d_env_s
{
	cachepic_t *(*hash)[CACHEPICHASHSIZE];
	cachepic_t *pics;
	int *numpics;
	const int *frame;
	const int *texturecompression_2d, *texturecompression, *nearest_2d;
	void (*con_printf)(const char *fmt, ...);
	void (*con_dprintf)(const char *fmt, ...);
	size_t (*copy)(char *dst, const char *src, size_t dsize, const char *func, unsigned line);
	void (*mark_used)(skinframe_t *skinframe);
	void (*purge)(skinframe_t *skinframe);
	void (*load)(cachepic_t *pic, unsigned int cachepicflags, int texflags);
	void (*autoload)(cachepic_t *pic);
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

void xrs_draw2d_pic(model_t *mod, float x, float y, cachepic_t *pic, float width, float height, float r, float g, float b, float a, int flags);
void xrs_draw2d_fill(model_t *mod, float x, float y, float width, float height, float r, float g, float b, float a, int flags);
void xrs_draw2d_rotpic(model_t *mod, float x, float y, cachepic_t *pic, float width, float height, float org_x, float org_y, float angle, float r, float g, float b, float a, int flags);
void xrs_draw2d_superpic(model_t *mod, float x, float y, cachepic_t *pic, float width, float height, const float corners[4][6], int flags);
void xrs_draw2d_line(model_t *mod, float half_x, float half_y, float x1, float y1, float x2, float y2, float r, float g, float b, float a);

qbool xrs_draw2d_fontwidths(const char *text, char *token, unsigned *token_len, float widths[256], float *scale);
void xrs_draw2d_loadfont_args(dp_font_t *font, const char *files, int argc, const char *const *argv, char mainfont[MAX_QPATH], float *scale, float *voffset);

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

/// what only the status bars themselves use (Bars in draw2d/bars.rs)
typedef struct xrs_sbar_bars_s
{
	const int *lines;
	const qbool *showscores;
	const cvar_t *hudselector, *flagstatus_right, *flagstatus_pos, *deathscoreboard, *kicktime;
	const float *dmg_time, *dmg_roll, *dmg_pitch;
	cachepic_t **disc, **sbar, **scorebar, **sbar_minimal, **sbar_overlay, **health;
	cachepic_t *(*ammo)[4];
	cachepic_t *(*armor)[3];
	cachepic_t *(*rogue_ammo)[3];
	cachepic_t **crosshair_left1, **crosshair_left2, **crosshair_right, **crosshair_center;
	void (*scoreboard)(void);
}
xrs_sbar_bars_t;
extern const xrs_sbar_bars_t xrs_sbar_bars;
void xrs_sbar_bar(void);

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
