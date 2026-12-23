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

// xonotic-rs: networked entities are crates/xrs/src/clents (states, delta encoding, frame databases, interpolation).
// This is the C side of it: what the Rust exports, and the few engine functions it calls back. Only for XRS_RUST.

#ifndef XRS_ENTS_H
#define XRS_ENTS_H

#include "quakedef.h"
#include "protocol.h"

// what CL_UpdateNetworkEntity reads besides cl (RenderSetup in clents/render.rs)
typedef struct xrs_entrender_s
{
	client_state_t *client;
	const matrix4x4_t *viewmodel_nobob;
	const matrix4x4_t *viewmodel_withbob;
	const unsigned char *pantscolormap; // [16][3]
	const unsigned char *shirtcolormap; // [16][3]
	float lerpexcess;
	float itembobheight;
	float itembobspeed;
	float maxdelta_server;
	float maxdelta_framegroups;
	int blendflags; // XRS_BLEND_*
	qbool nolerp;
	qbool fullbright;
	qbool noplayershadow;
	qbool nehahramovie;
	qbool tenebrae;
}
xrs_entrender_t;

// for VM_FrameBlendFromFrameGroupBlend
#define XRS_BLEND_LERPSPRITES 1
#define XRS_BLEND_LERPMODELS 2
#define XRS_BLEND_DEVELOPER 4
#define XRS_BLEND_FLAGS() ((r_lerpsprites.integer ? XRS_BLEND_LERPSPRITES : 0) | (r_lerpmodels.integer ? XRS_BLEND_LERPMODELS : 0) | (developer_extra.integer ? XRS_BLEND_DEVELOPER : 0))

// what an entity gives light to and leaves behind (EntLink and EntTrail in clents/render.rs)
typedef struct xrs_entlink_s
{
	float origin[3];
	int trailtype; // effectnameindex_t
	float dlightradius;
	float dlightcolor[3];
	float light[4]; // color and radius of the custom light of an entity with PFLAGS_FULLDYNAMIC, else 0
}
xrs_entlink_t;
typedef struct xrs_enttrail_s
{
	float origin[3];
	int trailtype; // effectnameindex_t
	float velocity[3]; // only for a trail that is allowed
}
xrs_enttrail_t;

// what the QuakeWorld player update reads besides cl (QwSetup in clents/qw.rs)
typedef struct xrs_entqw_s
{
	client_state_t *client;
	sizebuf_t *msg;
	int protocol;
	int developer;
	float rollangle;
	float rollspeed;
	unsigned int incoming_sequence;
	unsigned int outgoing_sequence;
}
xrs_entqw_t;

// one frame to one client in the DP5+ protocol (Send in clents/frame5.rs)
typedef struct xrs_entsend5_s
{
	prvm_prog_t *prog;
	model_t **models; // [MAX_MODELS]
	const int *stats; // [MAX_CL_STATS]
	unsigned char *statsdeltabits; // [(MAX_CL_STATS+7)/8]
	int *scratch; // [MAX_EDICTS]
	double time;
	int protocol;
	int maxclients;
	int developer;
	int maxsize;
	int viewentnum;
	unsigned int movesequence;
	qbool need_empty;
}
xrs_entsend5_t;

// a client's CSQC entity networking state (CsqcClient in clents/csqc.rs)
typedef struct xrs_entcsqc_s
{
	prvm_prog_t *prog;
	csqcentityframedb_t *history; // [NUM_CSQCENTITYDB_FRAMES]
	int *history_next;
	int *lastreset;
	int *numedicts;
	unsigned char *scope; // [MAX_EDICTS]
	unsigned int *sendflags; // [MAX_EDICTS]
	int *scratch; // [MAX_EDICTS]
	int maxclients;
	int developer;
	qbool randomize_order;
}
xrs_entcsqc_t;

// the Rust side
void xrs_entframe_ack(entityframe_database_t *d, int frame);
void xrs_entframe_fetch(entityframe_database_t *d, int framenum, entity_frame_t *f);
void xrs_entframe_read(client_state_t *c, sizebuf_t *msg, int protocol, int developer, int deltanum);
void xrs_entframe_write(sizebuf_t *msg, entityframe_database_t *d, int numstates, const entity_state_t *const *states, int viewentnum, const prvm_prog_t *prog, int protocol, int developer);
void xrs_entframe4_reset(entityframe4_database_t *d);
int xrs_entframe4_ack(entityframe4_database_t *d, int framenum, int developer);
void xrs_entframe4_read(client_state_t *c, sizebuf_t *msg, int protocol, int developer, int referenceframenum, int framenum, int enumber);
qbool xrs_entframe4_write(sizebuf_t *msg, int maxsize, entityframe4_database_t *d, int numstates, const entity_state_t *const *states, const prvm_prog_t *prog, int protocol, int developer);
void xrs_entframe5_read(client_state_t *c, sizebuf_t *msg, int developer);
qbool xrs_entframe5_write(const xrs_entsend5_t *send, sizebuf_t *msg, entityframe5_database_t *d, int numstates, const entity_state_t *const *states);
void xrs_entframe5_lost(entityframe5_database_t *d, int framenum, unsigned char *statsdeltabits, int *scratch);
void xrs_entframe5_ack(entityframe5_database_t *d, int framenum);
void xrs_entcsqc_lost(const xrs_entcsqc_t *client, int framenum);
qbool xrs_entcsqc_write(const xrs_entcsqc_t *client, sizebuf_t *msg, int maxsize, int numnumbers, const unsigned short *numbers, int framenum);
void xrs_entquake_read(client_state_t *c, sizebuf_t *msg, int protocol, int bits);
void xrs_entquake_dead(client_state_t *c);
qbool xrs_entquake_write(sizebuf_t *msg, int maxsize, int numstates, const entity_state_t *const *states, const prvm_prog_t *prog, int protocol, int developer);
void xrs_entqw_player(const xrs_entqw_t *q);
void xrs_entqw_read(const xrs_entqw_t *q, qbool delta);
void xrs_frameblend(frameblend_t *frameblend, const framegroupblend_t *framegroupblend, const model_t *model, double curtime, int flags);
void xrs_ent_update_render(entity_render_t *ent, double curtime, int blendflags);
void xrs_ent_update_network(const xrs_entrender_t *r, entity_t *e, int recursionlimit, qbool interpolate);
void xrs_ent_link(const entity_t *e, const unsigned char *palette_rgb, qbool nexuiz, xrs_entlink_t *l);
void xrs_ent_trail(const entity_t *e, qbool nexuiz, xrs_enttrail_t *t);
void xrs_ent_light_matrix(matrix4x4_t *out, const matrix4x4_t *m, float radius);
float xrs_cl_lerp_point(client_state_t *c, qbool syncbound, float lerpexcess);
void xrs_cl_lerp_player(client_state_t *c, float frac, qbool demoplayback);
void xrs_cl_viewmodel_state(client_state_t *c, qbool deathnoviewmodel, qbool transfusion);

// what it calls (com_ents.c, cl_ents.c, cl_ents5.c, cl_main.c, sv_ents.c, sv_ents5.c, sv_ents_csqc.c)
void xrs_ents_printf(const char *fmt, ...) DP_FUNC_PRINTF(1);
void xrs_ents_dprintf(const char *fmt, ...) DP_FUNC_PRINTF(1);
void xrs_ents_error(const char *fmt, ...) DP_FUNC_PRINTF(1) DP_FUNC_NORETURN;
void xrs_ents_expand(int num);
void xrs_ents_sent(int size, int num, int flags);
skeleton_t *xrs_ents_skeleton(int number, int modelindex, int numbones);
void xrs_ents_expand5(entityframe5_database_t *d, int newmax);
qbool xrs_ents_tagmatrix(const model_t *model, const frameblend_t *frameblend, const skeleton_t *skeleton, int tagindex, matrix4x4_t *out);
qbool xrs_ents_sendentity(int number, int sendflags);

// the layouts the Rust relies on
#define XRS_ENTS_AT(t, f, o) _Static_assert(offsetof(t, f) == (o), "layout crates/xrs/src/clents relies on")
#define XRS_ENTS_SIZE(t, s) _Static_assert(sizeof(t) == (s), "layout crates/xrs/src/clents relies on")
#if defined(__LP64__) || defined(_WIN64)
XRS_ENTS_SIZE(client_state_t, 2276264);
XRS_ENTS_AT(client_state_t, cmd, 8); XRS_ENTS_AT(client_state_t, stats, 18584); XRS_ENTS_AT(client_state_t, mviewangles, 19976); XRS_ENTS_AT(client_state_t, viewangles, 20000);
XRS_ENTS_AT(client_state_t, mpunchangle, 20012); XRS_ENTS_AT(client_state_t, punchangle, 20036); XRS_ENTS_AT(client_state_t, mpunchvector, 20048); XRS_ENTS_AT(client_state_t, punchvector, 20072);
XRS_ENTS_AT(client_state_t, mvelocity, 20084); XRS_ENTS_AT(client_state_t, velocity, 20108); XRS_ENTS_AT(client_state_t, mviewzoom, 20120); XRS_ENTS_AT(client_state_t, viewzoom, 20128);
XRS_ENTS_AT(client_state_t, fixangle, 20132); XRS_ENTS_AT(client_state_t, movement_predicted, 20134); XRS_ENTS_AT(client_state_t, movement_origin, 20136);
XRS_ENTS_AT(client_state_t, idealpitch, 20260); XRS_ENTS_AT(client_state_t, intermission, 85880); XRS_ENTS_AT(client_state_t, mtime, 85896); XRS_ENTS_AT(client_state_t, time, 85912);
XRS_ENTS_AT(client_state_t, model_precache, 86080); XRS_ENTS_AT(client_state_t, viewentity, 1757760); XRS_ENTS_AT(client_state_t, playerentity, 1757768);
XRS_ENTS_AT(client_state_t, maxclients, 1757772); XRS_ENTS_AT(client_state_t, viewent, 1757888); XRS_ENTS_AT(client_state_t, scores, 1759336); XRS_ENTS_AT(client_state_t, entitydatabase, 1759616);
XRS_ENTS_AT(client_state_t, entitydatabase4, 1759624); XRS_ENTS_AT(client_state_t, entitydatabaseqw, 1759632); XRS_ENTS_AT(client_state_t, lastquakeentity, 1759640);
XRS_ENTS_AT(client_state_t, isquakeentity, 1759644); XRS_ENTS_AT(client_state_t, max_entities, 1792464); XRS_ENTS_AT(client_state_t, entities, 1792504);
XRS_ENTS_AT(client_state_t, csqcrenderentities, 1792512); XRS_ENTS_AT(client_state_t, max_csqcrenderentities, 1792468); XRS_ENTS_AT(client_state_t, entities_active, 1792528);
XRS_ENTS_AT(client_state_t, num_entities, 1792600); XRS_ENTS_AT(client_state_t, qw_modelindex_player, 1794140); XRS_ENTS_AT(client_state_t, qw_validsequence, 1800304);
XRS_ENTS_AT(client_state_t, qw_deltasequence, 1800308); XRS_ENTS_AT(client_state_t, csqc_server2csqcentitynumber, 1800564);
XRS_ENTS_SIZE(entity_t, 1440);
XRS_ENTS_AT(entity_t, state_baseline, 0); XRS_ENTS_AT(entity_t, state_previous, 184); XRS_ENTS_AT(entity_t, state_current, 368); XRS_ENTS_AT(entity_t, persistent, 552);
XRS_ENTS_AT(entity_t, render, 632);
XRS_ENTS_SIZE(entity_state_t, 184);
XRS_ENTS_AT(entity_state_t, time, 0); XRS_ENTS_AT(entity_state_t, origin, 20); XRS_ENTS_AT(entity_state_t, angles, 32); XRS_ENTS_AT(entity_state_t, effects, 44);
XRS_ENTS_AT(entity_state_t, number, 52); XRS_ENTS_AT(entity_state_t, modelindex, 54); XRS_ENTS_AT(entity_state_t, frame, 56); XRS_ENTS_AT(entity_state_t, tagentity, 58);
XRS_ENTS_AT(entity_state_t, traileffectnum, 70); XRS_ENTS_AT(entity_state_t, light, 72); XRS_ENTS_AT(entity_state_t, active, 80); XRS_ENTS_AT(entity_state_t, internaleffects, 90);
XRS_ENTS_AT(entity_state_t, tagindex, 91); XRS_ENTS_AT(entity_state_t, colormod, 92); XRS_ENTS_AT(entity_state_t, glowmod, 95); XRS_ENTS_AT(entity_state_t, framegroupblend, 104);
XRS_ENTS_AT(entity_state_t, skeletonobject, 168);
XRS_ENTS_SIZE(entity_persistent_t, 80);
XRS_ENTS_AT(entity_persistent_t, trail_origin, 0); XRS_ENTS_AT(entity_persistent_t, oldorigin, 12); XRS_ENTS_AT(entity_persistent_t, oldangles, 24); XRS_ENTS_AT(entity_persistent_t, neworigin, 36);
XRS_ENTS_AT(entity_persistent_t, newangles, 48); XRS_ENTS_AT(entity_persistent_t, lerpstarttime, 60); XRS_ENTS_AT(entity_persistent_t, lerpdeltatime, 64);
XRS_ENTS_AT(entity_persistent_t, muzzleflash, 68); XRS_ENTS_AT(entity_persistent_t, trail_allowed, 76);
XRS_ENTS_SIZE(entity_render_t, 808);
XRS_ENTS_AT(entity_render_t, matrix, 0); XRS_ENTS_AT(entity_render_t, inversematrix, 64); XRS_ENTS_AT(entity_render_t, alpha, 128); XRS_ENTS_AT(entity_render_t, scale, 132);
XRS_ENTS_AT(entity_render_t, model, 144); XRS_ENTS_AT(entity_render_t, entitynumber, 152); XRS_ENTS_AT(entity_render_t, colormap_pantscolor, 156); XRS_ENTS_AT(entity_render_t, colormap_shirtcolor, 168);
XRS_ENTS_AT(entity_render_t, effects, 180); XRS_ENTS_AT(entity_render_t, internaleffects, 184); XRS_ENTS_AT(entity_render_t, skinnum, 188); XRS_ENTS_AT(entity_render_t, flags, 192);
XRS_ENTS_AT(entity_render_t, colormod, 196); XRS_ENTS_AT(entity_render_t, glowmod, 208); XRS_ENTS_AT(entity_render_t, framegroupblend, 224); XRS_ENTS_AT(entity_render_t, shadertime, 288);
XRS_ENTS_AT(entity_render_t, mins, 296); XRS_ENTS_AT(entity_render_t, maxs, 308); XRS_ENTS_AT(entity_render_t, frameblend, 320); XRS_ENTS_AT(entity_render_t, skeleton, 384);
XRS_ENTS_AT(entity_render_t, allowdecals, 708);
XRS_ENTS_SIZE(entity_frame_t, 12058664);
XRS_ENTS_AT(entity_frame_t, time, 0); XRS_ENTS_AT(entity_frame_t, framenum, 8); XRS_ENTS_AT(entity_frame_t, numentities, 12); XRS_ENTS_AT(entity_frame_t, eye, 24);
XRS_ENTS_AT(entity_frame_t, entitydata, 40);
XRS_ENTS_SIZE(entity_frameinfo_t, 24);
XRS_ENTS_AT(entity_frameinfo_t, framenum, 8); XRS_ENTS_AT(entity_frameinfo_t, firstentity, 12); XRS_ENTS_AT(entity_frameinfo_t, endentity, 16);
XRS_ENTS_SIZE(entityframe_database_t, 36177512);
XRS_ENTS_AT(entityframe_database_t, numframes, 0); XRS_ENTS_AT(entityframe_database_t, latestframenum, 4); XRS_ENTS_AT(entityframe_database_t, ackframenum, 8);
XRS_ENTS_AT(entityframe_database_t, eye, 12); XRS_ENTS_AT(entityframe_database_t, frames, 24); XRS_ENTS_AT(entityframe_database_t, entitydata, 1560); XRS_ENTS_AT(entityframe_database_t, deltaframe, 12060184);
XRS_ENTS_AT(entityframe_database_t, framedata, 24118848);
XRS_ENTS_SIZE(entity_database4_commit_t, 24);
XRS_ENTS_AT(entity_database4_commit_t, framenum, 0); XRS_ENTS_AT(entity_database4_commit_t, numentities, 4); XRS_ENTS_AT(entity_database4_commit_t, maxentities, 8);
XRS_ENTS_AT(entity_database4_commit_t, entity, 16);
XRS_ENTS_SIZE(entityframe4_database_t, 1576);
XRS_ENTS_AT(entityframe4_database_t, referenceframenum, 8); XRS_ENTS_AT(entityframe4_database_t, maxreferenceentities, 12); XRS_ENTS_AT(entityframe4_database_t, referenceentity, 16);
XRS_ENTS_AT(entityframe4_database_t, commit, 24); XRS_ENTS_AT(entityframe4_database_t, currentcommit, 1560); XRS_ENTS_AT(entityframe4_database_t, currententitynumber, 1568);
XRS_ENTS_AT(entityframe4_database_t, latestframenumber, 1572);
XRS_ENTS_SIZE(entityframeqw_snapshot_t, 11792);
XRS_ENTS_AT(entityframeqw_snapshot_t, invalid, 8); XRS_ENTS_AT(entityframeqw_snapshot_t, num_entities, 12); XRS_ENTS_AT(entityframeqw_snapshot_t, entities, 16);
XRS_ENTS_SIZE(scoreboard_t, 1576);
XRS_ENTS_AT(scoreboard_t, colors, 132);
XRS_ENTS_SIZE(model_t, 3272);
XRS_ENTS_AT(model_t, name, 0); XRS_ENTS_AT(model_t, type, 136); XRS_ENTS_AT(model_t, effects, 160); XRS_ENTS_AT(model_t, numframes, 164); XRS_ENTS_AT(model_t, numskins, 168);
XRS_ENTS_AT(model_t, normalmins, 176); XRS_ENTS_AT(model_t, normalmaxs, 188); XRS_ENTS_AT(model_t, yawmins, 200); XRS_ENTS_AT(model_t, yawmaxs, 212); XRS_ENTS_AT(model_t, rotatedmins, 224);
XRS_ENTS_AT(model_t, rotatedmaxs, 236); XRS_ENTS_AT(model_t, animscenes, 264); XRS_ENTS_AT(model_t, num_bones, 504); XRS_ENTS_AT(model_t, nolerp, 3268);
XRS_ENTS_SIZE(animscene_t, 48);
XRS_ENTS_AT(animscene_t, firstframe, 32); XRS_ENTS_AT(animscene_t, framecount, 36); XRS_ENTS_AT(animscene_t, loop, 40); XRS_ENTS_AT(animscene_t, framerate, 44);
XRS_ENTS_SIZE(prvm_prog_t, 377208);
XRS_ENTS_AT(prvm_prog_t, num_edicts, 375496); XRS_ENTS_AT(prvm_prog_t, max_edicts, 375500); XRS_ENTS_AT(prvm_prog_t, edicts, 375512); XRS_ENTS_AT(prvm_prog_t, fieldoffsets, 375540);
XRS_ENTS_SIZE(prvm_edict_t, 32);
XRS_ENTS_AT(prvm_edict_t, priv, 16); XRS_ENTS_AT(prvm_edict_t, fields, 24);
XRS_ENTS_SIZE(struct edict_engineprivate_s, 904);
XRS_ENTS_AT(struct edict_engineprivate_s, baseline, 528);
XRS_ENTS_SIZE(xrs_entrender_t, 72);
XRS_ENTS_SIZE(xrs_entqw_t, 40);
XRS_ENTS_SIZE(xrs_entsend5_t, 80);
XRS_ENTS_SIZE(xrs_entcsqc_t, 80);
XRS_ENTS_SIZE(csqcentityframedb_t, 1544); XRS_ENTS_AT(csqcentityframedb_t, entno, 8); XRS_ENTS_AT(csqcentityframedb_t, sendflags, 520);
XRS_ENTS_SIZE(entityframe5_packetlog_t, 8232); XRS_ENTS_AT(entityframe5_packetlog_t, states, 8); XRS_ENTS_AT(entityframe5_packetlog_t, statsdeltabits, 8200);
XRS_ENTS_AT(entityframe5_database_t, packetlog, 8); XRS_ENTS_AT(entityframe5_database_t, maxedicts, 526856); XRS_ENTS_AT(entityframe5_database_t, deltabits, 526864);
XRS_ENTS_AT(entityframe5_database_t, priorities, 526872); XRS_ENTS_AT(entityframe5_database_t, updateframenum, 526880); XRS_ENTS_AT(entityframe5_database_t, states, 526888);
XRS_ENTS_AT(entityframe5_database_t, visiblebits, 526896); XRS_ENTS_AT(entityframe5_database_t, prioritychaincounts, 526904); XRS_ENTS_AT(entityframe5_database_t, prioritychains, 527032);
#endif
_Static_assert(offsetof(prvm_prog_fieldoffsets_t, SendEntity) == 0 && sizeof(prvm_vec_t) == 4 && sizeof(prvm_int_t) == 4, "layout crates/xrs/src/clents relies on");
_Static_assert(MAX_EDICTS == 32768 && MAX_MODELS == 8192 && MAX_CL_STATS == 256 && MAX_ENTITY_HISTORY == 64 && MAX_ENTITY_DATABASE == 65536 && MAX_FRAMEBLENDS == 8 && MAX_FRAMEGROUPBLENDS == 4, "constants crates/xrs/src/clents relies on");
_Static_assert(ENTITYFRAME5_MAXPACKETLOGS == 64 && ENTITYFRAME5_MAXSTATES == 1024 && ENTITYFRAME5_PRIORITYLEVELS == 32 && NUM_CSQCENTITIES_PER_FRAME == 256 && NUM_CSQCENTITYDB_FRAMES == 256, "constants crates/xrs/src/clents relies on");
_Static_assert(sizeof(xrs_entlink_t) == 48 && sizeof(xrs_enttrail_t) == 28 && EFFECT_TR_ROCKET == 25 && EFFECT_TR_GRENADE == 26 && EFFECT_TR_BLOOD == 27 && EFFECT_TR_WIZSPIKE == 28 && EFFECT_TR_SLIGHTBLOOD == 29 && EFFECT_TR_KNIGHTSPIKE == 30 && EFFECT_TR_VORESPIKE == 31 && EFFECT_TR_NEHAHRASMOKE == 32 && EFFECT_TR_NEXUIZPLASMA == 33 && EFFECT_TR_GLOWTRAIL == 34, "constants crates/xrs/src/clents relies on");
_Static_assert(ACTIVE_NOT == 0 && ACTIVE_NETWORK == 1 && mod_sprite == 2 && mod_alias == 3 && QW_UPDATE_BACKUP == 64 && QW_MAX_PACKET_ENTITIES == 64, "constants crates/xrs/src/clents relies on");
_Static_assert(PROTOCOL_DARKPLACES8 == 1 && PROTOCOL_DARKPLACES7 == 2 && PROTOCOL_DARKPLACES6 == 3 && PROTOCOL_DARKPLACES5 == 4 && PROTOCOL_DARKPLACES4 == 5 && PROTOCOL_DARKPLACES3 == 6 && PROTOCOL_DARKPLACES2 == 7 && PROTOCOL_DARKPLACES1 == 8, "protocolversion_t values crates/xrs/src/clents relies on");
_Static_assert(PROTOCOL_QUAKEDP == 9 && PROTOCOL_NEHAHRAMOVIE == 10 && PROTOCOL_QUAKE == 11 && PROTOCOL_QUAKEWORLD == 12 && PROTOCOL_NEHAHRABJP == 13 && PROTOCOL_NEHAHRABJP2 == 14 && PROTOCOL_NEHAHRABJP3 == 15, "protocolversion_t values crates/xrs/src/clents relies on");

#endif
