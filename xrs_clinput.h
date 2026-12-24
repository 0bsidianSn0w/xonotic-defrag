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

// xonotic-rs: input, movement prediction and the client's move packets are crates/xrs/src/clinput. This is the C side
// of it: where the engine keeps what the Rust reads, what the Rust exports, and what it calls back.
// Only for cl_input.c with XRS_RUST.

#ifndef XRS_CLINPUT_H
#define XRS_CLINPUT_H

#include "quakedef.h"

// every cvar the Rust reads, when it needs it (QuakeC called in between may change them).
// tests/clinput_diff.rs checks that clinput.rs has the same names in the same order
#define XRS_CLINPUT_CVARS(X) \
	X(cl_upspeed) X(cl_forwardspeed) X(cl_backspeed) X(cl_sidespeed) X(cl_movespeedkey) X(cl_movecliptokeyboard) \
	X(cl_yawspeed) X(cl_pitchspeed) X(cl_anglespeedkey) \
	X(cl_movement) X(cl_movement_replay) X(cl_movement_nettimeout) X(cl_movement_minping) X(cl_movement_track_canjump) \
	X(cl_movement_maxspeed) X(cl_movement_maxairspeed) X(cl_movement_stopspeed) X(cl_movement_friction) \
	X(cl_movement_wallfriction) X(cl_movement_waterfriction) X(cl_movement_edgefriction) X(cl_movement_stepheight) \
	X(cl_movement_accelerate) X(cl_movement_airaccelerate) X(cl_movement_wateraccelerate) X(cl_movement_jumpvelocity) \
	X(cl_movement_airaccel_qw) X(cl_movement_airaccel_sideways_friction) X(cl_nopred) \
	X(in_pitch_min) X(in_pitch_max) \
	X(m_filter) X(m_accelerate) X(m_accelerate_minspeed) X(m_accelerate_maxspeed) X(m_accelerate_filter) \
	X(m_accelerate_power_offset) X(m_accelerate_power) X(m_accelerate_power_senscap) X(m_accelerate_power_strength) \
	X(m_accelerate_natural_strength) X(m_accelerate_natural_accelsenscap) X(m_accelerate_natural_offset) \
	X(cl_netfps) X(cl_netrepeatinput) X(cl_netimmediatebuttons) X(cl_nodelta) X(cl_csqc_generatemousemoveevents) \
	X(v_flipped) X(vid_conwidth) X(vid_conheight) X(sensitivity) X(lookstrafe) X(freelook) \
	X(m_pitch) X(m_yaw) X(m_forward) X(m_side) X(cl_prydoncursor) X(cl_prydoncursor_notrace) \
	X(sv_gravity) X(host_timescale) X(cl_rate) X(developer_networkentities) X(collision_extendmovelength)

// every button the Rust reads
#define XRS_CLINPUT_BUTTONS(X) \
	X(in_klook) X(in_mlook) X(in_left) X(in_right) X(in_forward) X(in_back) X(in_lookup) X(in_lookdown) \
	X(in_moveleft) X(in_moveright) X(in_strafe) X(in_speed) X(in_up) X(in_down) \
	X(in_attack) X(in_jump) X(in_use) X(in_button3) X(in_button4) X(in_button5) X(in_button6) X(in_button7) X(in_button8) \
	X(in_button9) X(in_button10) X(in_button11) X(in_button12) X(in_button13) X(in_button14) X(in_button15) X(in_button16)

// what CL_Input keeps between frames (the static variables of the C)
typedef struct xrs_clinput_mouse_s
{
	float old_x, old_y;
	float averagespeed;
	int oldwindow[2];
}
xrs_clinput_mouse_t;

// CL_TraceBox, CL_TraceLine and CL_TracePoint
typedef trace_t xrs_clinput_trace_box_t(const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int type, prvm_edict_t *passedict, int hitsupercontentsmask, int skipsupercontentsmask, int skipmaterialflagsmask, float extend, qbool hitnetworkbrushmodels, qbool hitnetworkplayers, int *hitnetworkentity, qbool hitcsqcentities);
typedef trace_t xrs_clinput_trace_line_t(const vec3_t start, const vec3_t end, int type, prvm_edict_t *passedict, int hitsupercontentsmask, int skipsupercontentsmask, int skipmaterialflagsmask, float extend, qbool hitnetworkbrushmodels, qbool hitnetworkplayers, int *hitnetworkentity, qbool hitcsqcentities, qbool hitsurfaces);
typedef trace_t xrs_clinput_trace_point_t(const vec3_t start, int type, prvm_edict_t *passedict, int hitsupercontentsmask, int skipsupercontentsmask, int skipmaterialflagsmask, qbool hitnetworkbrushmodels, qbool hitnetworkplayers, int *hitnetworkentity, qbool hitcsqcentities);

// Env in clinput.rs: only pointers
typedef struct xrs_clinput_env_s
{
#define XRS_CLINPUT_POINTER(name) const cvar_t *name;
	XRS_CLINPUT_CVARS(XRS_CLINPUT_POINTER)
#undef XRS_CLINPUT_POINTER
#define XRS_CLINPUT_POINTER(name) kbutton_t *name;
	XRS_CLINPUT_BUTTONS(XRS_CLINPUT_POINTER)
#undef XRS_CLINPUT_POINTER
	client_state_t *client;
	xrs_clinput_mouse_t *mouse;
	float *mouse_x;
	float *mouse_y;
	const float *windowmouse_x;
	const float *windowmouse_y;
	const int *vid_width;
	const int *vid_height;
	const qbool *vid_activewindow;
	const keydest_t *key_dest;
	const int *key_consoleactive;
	const qbool *noclip_anglehack;
	const qbool *csqc_loaded;
	int *ignoremousemoves;
	int *impulse;
	const matrix4x4_t *view_matrix;
	const float *frustum_x;
	const float *frustum_y;
	const double *realtime;
	const gamemode_t *gamemode;
	// cls
	const cactive_t *state;
	const qbool *demorecording;
	const qbool *demoplayback;
	const protocolversion_t *protocol;
	const int *signon;
	netconn_t *const *netcon;
	cl_downloadack_t *downloadack;
	const unsigned int *servermovesequence;
	const int *proquake_servermod;
	// the functions of cl_collision.c
	xrs_clinput_trace_box_t *trace_box;
	xrs_clinput_trace_line_t *trace_line;
	xrs_clinput_trace_point_t *trace_point;
}
xrs_clinput_env_t;

_Static_assert(sizeof(xrs_clinput_env_t) == (65 + 31 + 32) * sizeof(void *) && offsetof(xrs_clinput_env_t, in_klook) == 65 * sizeof(void *) && offsetof(xrs_clinput_env_t, client) == (65 + 31) * sizeof(void *), "xrs_clinput_env_t differs from clinput.rs");
_Static_assert(sizeof(xrs_clinput_mouse_t) == 20 && sizeof(trace_t) == 144 && offsetof(trace_t, fraction) == 8 && offsetof(trace_t, endpos) == 16 && offsetof(trace_t, plane) == 40 && MOVE_NORMAL == 0 && MOVE_NOMONSTERS == 1, "structs differ from clinput");
_Static_assert(sizeof(kbutton_t) == 12 && offsetof(kbutton_t, state) == 8, "kbutton_t differs from clinput/buttons.rs");
_Static_assert(sizeof(cl_downloadack_t) == 8 && offsetof(cl_downloadack_t, size) == 4 && CL_MAX_DOWNLOADACKS == 4, "cl_downloadack_t differs from clinput/packet.rs");
_Static_assert(sizeof(cl_clientmovement_state_t) == 216 && offsetof(cl_clientmovement_state_t, origin) == 8 && offsetof(cl_clientmovement_state_t, velocity) == 20 && offsetof(cl_clientmovement_state_t, mins) == 32 && offsetof(cl_clientmovement_state_t, maxs) == 44 && offsetof(cl_clientmovement_state_t, onground) == 56 && offsetof(cl_clientmovement_state_t, crouched) == 57 && offsetof(cl_clientmovement_state_t, watertype) == 60 && offsetof(cl_clientmovement_state_t, waterlevel) == 64 && offsetof(cl_clientmovement_state_t, waterjumptime) == 68 && offsetof(cl_clientmovement_state_t, cmd) == 72, "cl_clientmovement_state_t differs from clinput/mover.rs");
_Static_assert(sizeof(usercmd_t) == 144 && offsetof(usercmd_t, time) == 96 && offsetof(usercmd_t, msec) == 108 && offsetof(usercmd_t, frametime) == 128 && offsetof(usercmd_t, crouch) == 138, "usercmd_t differs from sys.rs");
_Static_assert(sizeof(keydest_t) == 4 && key_game == 0 && sizeof(cactive_t) == 4 && ca_connected == 3 && SIGNONS == 4 && sizeof(protocolversion_t) == 4 && sizeof(gamemode_t) == 4, "enums differ from clinput");
_Static_assert(PROTOCOL_UNKNOWN == 0 && PROTOCOL_DARKPLACES8 == 1 && PROTOCOL_DARKPLACES7 == 2 && PROTOCOL_DARKPLACES6 == 3 && PROTOCOL_DARKPLACES5 == 4 && PROTOCOL_DARKPLACES4 == 5 && PROTOCOL_DARKPLACES3 == 6 && PROTOCOL_DARKPLACES2 == 7 && PROTOCOL_DARKPLACES1 == 8 && PROTOCOL_QUAKEDP == 9 && PROTOCOL_NEHAHRAMOVIE == 10 && PROTOCOL_QUAKE == 11 && PROTOCOL_QUAKEWORLD == 12 && PROTOCOL_NEHAHRABJP == 13 && PROTOCOL_NEHAHRABJP2 == 14 && PROTOCOL_NEHAHRABJP3 == 15, "protocols differ from clinput/packet.rs");
_Static_assert(clc_move == 3 && clc_ackdownloaddata == 51 && clc_ackframe == 50 && qw_clc_move == 3 && qw_clc_delta == 5 && QW_UPDATE_BACKUP == 64 && LATESTFRAMENUMS == 32 && CL_MAX_USERCMDS == 128, "constants differ from clinput/packet.rs");
_Static_assert(QW_CM_ANGLE1 == 1 && QW_CM_ANGLE3 == 2 && QW_CM_FORWARD == 4 && QW_CM_SIDE == 8 && QW_CM_UP == 16 && QW_CM_BUTTONS == 32 && QW_CM_IMPULSE == 64 && QW_CM_ANGLE2 == 128, "constants differ from clinput/packet.rs");
_Static_assert(SUPERCONTENTS_LIQUIDSMASK == 14 && SUPERCONTENTS_LAVA == 8 && SUPERCONTENTS_SLIME == 4 && WATERLEVEL_SUBMERGED == 3, "constants differ from clinput/mover.rs");
_Static_assert(MOVEFLAG_VALID == 0x80000000 && MOVEFLAG_Q2AIRACCELERATE == 1 && MOVEFLAG_NOGRAVITYONGROUND == 2 && MOVEFLAG_GRAVITYUNAFFECTEDBYTICRATE == 4, "constants differ from clinput/physics.rs");
_Static_assert(STAT_HEALTH == 0 && STAT_MOVEVARS_AIRACCEL_QW_STRETCHFACTOR == 220 && STAT_MOVEVARS_AIRCONTROL_PENALTY == 221 && STAT_MOVEVARS_AIRSPEEDLIMIT_NONQW == 222 && STAT_MOVEVARS_AIRSTRAFEACCEL_QW == 223 && STAT_MOVEVARS_AIRCONTROL_POWER == 224 && STAT_MOVEFLAGS == 225 && STAT_MOVEVARS_WARSOWBUNNY_AIRFORWARDACCEL == 226 && STAT_MOVEVARS_WARSOWBUNNY_ACCEL == 227 && STAT_MOVEVARS_WARSOWBUNNY_TOPSPEED == 228 && STAT_MOVEVARS_WARSOWBUNNY_TURNACCEL == 229 && STAT_MOVEVARS_WARSOWBUNNY_BACKTOSIDERATIO == 230 && STAT_MOVEVARS_AIRSTOPACCELERATE == 231 && STAT_MOVEVARS_AIRSTRAFEACCELERATE == 232 && STAT_MOVEVARS_MAXAIRSTRAFESPEED == 233 && STAT_MOVEVARS_AIRCONTROL == 234 && STAT_MOVEVARS_WALLFRICTION == 237 && STAT_MOVEVARS_FRICTION == 238 && STAT_MOVEVARS_WATERFRICTION == 239 && STAT_MOVEVARS_TICRATE == 240 && STAT_MOVEVARS_TIMESCALE == 241 && STAT_MOVEVARS_GRAVITY == 242 && STAT_MOVEVARS_STOPSPEED == 243 && STAT_MOVEVARS_MAXSPEED == 244 && STAT_MOVEVARS_SPECTATORMAXSPEED == 245 && STAT_MOVEVARS_ACCELERATE == 246 && STAT_MOVEVARS_AIRACCELERATE == 247 && STAT_MOVEVARS_WATERACCELERATE == 248 && STAT_MOVEVARS_ENTGRAVITY == 249 && STAT_MOVEVARS_JUMPVELOCITY == 250 && STAT_MOVEVARS_EDGEFRICTION == 251 && STAT_MOVEVARS_MAXAIRSPEED == 252 && STAT_MOVEVARS_STEPHEIGHT == 253 && STAT_MOVEVARS_AIRACCEL_QW == 254 && STAT_MOVEVARS_AIRACCEL_SIDEWAYS_FRICTION == 255, "stats differ from clinput/movevars.rs");

// exported by the Rust (false: a third key is down for this button)
qbool xrs_cl_key_down(kbutton_t *b, int k);
void xrs_cl_key_up(kbutton_t *b, int k);
void xrs_cl_key_unstick(kbutton_t *b);
float xrs_cl_key_state(kbutton_t *b);
void xrs_cl_input(const xrs_clinput_env_t *env);
void xrs_cl_update_move_vars(const xrs_clinput_env_t *env);
void xrs_cl_playermove_frame(const xrs_clinput_env_t *env, cl_clientmovement_state_t *s);
void xrs_cl_movement_replay(const xrs_clinput_env_t *env);
void xrs_cl_new_frame_received(client_state_t *client, int num);
void xrs_cl_rotate_moves(const xrs_clinput_env_t *env, const matrix4x4_t *m);
// true: the connection's reliable message has overflowed
qbool xrs_cl_send_move(const xrs_clinput_env_t *env);

// called by the Rust
void xrs_clinput_devices(void);
void xrs_clinput_stop_pitch_drift(void);
void xrs_clinput_csqc_event(int type, float x, float y);
void xrs_clinput_trace_cursor(void);
qbool xrs_clinput_can_send(void);
void xrs_clinput_ack_sent(int framenum);
void xrs_clinput_send(sizebuf_t *buf, int rate);

#endif
