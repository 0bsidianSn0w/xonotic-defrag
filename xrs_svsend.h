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

// xonotic-rs: what the server sends to its clients and what it reads from them is crates/xrs/src/svsend.
// This is the C side of it: what the Rust exports, and the few functions it calls back. Only for XRS_RUST.

#ifndef XRS_SVSEND_H
#define XRS_SVSEND_H

#include "quakedef.h"

// sv_send.c
void xrs_svsend_clientprint(const char *msg);
void xrs_svsend_clientcommands(const char *text);
void xrs_svsend_broadcastprint(const char *msg);
void xrs_svsend_particle(const vec3_t org, const vec3_t dir, int color, int count);
void xrs_svsend_effect(const vec3_t org, int modelindex, int startframe, int framecount, int framerate);
void xrs_svsend_sound(prvm_edict_t *entity, int channel, const char *sample, int volume, float attenuation, qbool reliable, float speed);
void xrs_svsend_pointsound(const vec3_t origin, const char *sample, int volume, float attenuation, float speed);
qbool xrs_svsend_canseebox(int numtraces, vec_t eyejitter, vec_t enlarge, vec_t entboxexpand, const vec3_t eye, const vec3_t entboxmins, const vec3_t entboxmaxs);
void xrs_svsend_markentity(entity_state_t *s, client_t *client);
void xrs_svsend_addcameraeyes(void);
void xrs_svsend_clientdata(client_t *client, prvm_edict_t *ent, sizebuf_t *msg, int *stats);
void xrs_svsend_flushbroadcast(void);
void xrs_svsend_clientmessages(void);

// sv_ents.c, protocol.c
void xrs_svsend_writeentities(client_t *client, prvm_edict_t *clent, sizebuf_t *msg, int maxsize);
void xrs_svsend_updatestats(const int *stats);
void xrs_svsend_writestats(void);

// sv_user.c
void xrs_svsend_prespawn(void);
void xrs_svsend_spawn(void);
void xrs_svsend_begin(void);
void xrs_svsend_setidealpitch(void);
void xrs_svsend_playerphysics(void);
void xrs_svsend_applymove(void);
void xrs_svsend_readmessage(void);

// sv_main.c
void xrs_svsend_serverinfo(client_t *client);
void xrs_svsend_connect(int clientnum, netconn_t *netconnection);
void xrs_svsend_drop(qbool leaving, const char *reason);
int xrs_svsend_modelindex(const char *s, int precachemode);
int xrs_svsend_soundindex(const char *s, int precachemode);
int xrs_svsend_particleeffectindex(const char *name);
model_t *xrs_svsend_modelbyindex(int modelindex);
model_t *xrs_svsend_modelfromedict(prvm_edict_t *ed);
void xrs_svsend_baselines(void);
void xrs_svsend_savespawnparms(void);
/// to be called after writing sv.model_precache or sv.sound_precache directly
void xrs_svsend_forgetnames(void);

// called by the Rust
extern const double *const xrs_svsend_realtime;
void xrs_svsend_connected(client_t *client);
void xrs_svsend_autodemo(client_t *client);
void xrs_svsend_demoprogs(client_t *client);

_Static_assert(sizeof(void *) != 8 || (sizeof(server_t) == 9723432
	&& offsetof(server_t, active) == 0
	&& offsetof(server_t, paused) == 1
	&& offsetof(server_t, pausedstart) == 8
	&& offsetof(server_t, loadgame) == 16
	&& offsetof(server_t, protocol) == 20
	&& offsetof(server_t, time) == 24
	&& offsetof(server_t, frametime) == 32
	&& offsetof(server_t, spawnframe) == 40
	&& offsetof(server_t, perf_acc_offset_samples) == 88
	&& offsetof(server_t, lastcheck) == 92
	&& offsetof(server_t, lastchecktime) == 96
	&& offsetof(server_t, csqc_progcrc) == 104
	&& offsetof(server_t, csqc_progsize) == 108
	&& offsetof(server_t, csqc_progname) == 112
	&& offsetof(server_t, world) == 240
	&& offsetof(server_t, worldbasename) == 393776
	&& offsetof(server_t, worldname) == 393904
	&& offsetof(server_t, worldnamenoextension) == 394032
	&& offsetof(server_t, worldmodel) == 394160
	&& offsetof(server_t, model_precache) == 394168
	&& offsetof(server_t, models) == 1442744
	&& offsetof(server_t, sound_precache) == 1508280
	&& offsetof(server_t, lightstyles) == 2032568
	&& offsetof(server_t, state) == 2048952
	&& offsetof(server_t, datagram) == 2048960
	&& offsetof(server_t, datagram_buf) == 2048992
	&& offsetof(server_t, reliable_datagram) == 2114528
	&& offsetof(server_t, reliable_datagram_buf) == 2114560
	&& offsetof(server_t, signon) == 2180096
	&& offsetof(server_t, signon_buf) == 2180128
	&& offsetof(server_t, connectfloodaddresses) == 2245664
	&& offsetof(server_t, getstatusfloodaddresses) == 2250016
	&& offsetof(server_t, particleeffectnamesloaded) == 2284832
	&& offsetof(server_t, particleeffectname) == 2284833
	&& offsetof(server_t, writeentitiestoclient_stats_culled_pvs) == 2809124
	&& offsetof(server_t, writeentitiestoclient_stats_culled_trace) == 2809128
	&& offsetof(server_t, writeentitiestoclient_stats_visibleentities) == 2809132
	&& offsetof(server_t, writeentitiestoclient_stats_totalentities) == 2809136
	&& offsetof(server_t, writeentitiestoclient_cliententitynumber) == 2809140
	&& offsetof(server_t, writeentitiestoclient_clientnumber) == 2809144
	&& offsetof(server_t, writeentitiestoclient_msg) == 2809152
	&& offsetof(server_t, writeentitiestoclient_eyes) == 2809160
	&& offsetof(server_t, writeentitiestoclient_numeyes) == 2809352
	&& offsetof(server_t, writeentitiestoclient_pvs) == 2809360
	&& offsetof(server_t, writeentitiestoclient_sendstates) == 2809368
	&& offsetof(server_t, writeentitiestoclient_csqcsendstates) == 3071512
	&& offsetof(server_t, numsendentities) == 3137048
	&& offsetof(server_t, sendentities) == 3137056
	&& offsetof(server_t, sendentitiesindex) == 9166368
	&& offsetof(server_t, sententitiesmark) == 9428512
	&& offsetof(server_t, sententities) == 9428516
	&& offsetof(server_t, sententitiesconsideration) == 9559588
	&& offsetof(server_t, csqcentityversion) == 9690660), "server_t differs from src/svsend/types.rs");
_Static_assert(sizeof(void *) != 8 || (sizeof(server_static_t) == 1352
	&& offsetof(server_static_t, maxclients) == 0
	&& offsetof(server_static_t, maxclients_next) == 4
	&& offsetof(server_static_t, clients) == 8
	&& offsetof(server_static_t, serverflags) == 16
	&& offsetof(server_static_t, changelevel_issued) == 20
	&& offsetof(server_static_t, serverinfo) == 21
	&& offsetof(server_static_t, csqc_progdata) == 1304
	&& offsetof(server_static_t, csqc_progsize_deflated) == 1312
	&& offsetof(server_static_t, csqc_progdata_deflated) == 1320
	&& offsetof(server_static_t, threaded) == 1328
	&& offsetof(server_static_t, threadstop) == 1329
	&& offsetof(server_static_t, threadmutex) == 1336
	&& offsetof(server_static_t, thread) == 1344), "server_static_t differs from src/svsend/types.rs");
_Static_assert(sizeof(void *) != 8 || (sizeof(client_t) == 775024
	&& offsetof(client_t, active) == 0
	&& offsetof(client_t, clientconnectcalled) == 1
	&& offsetof(client_t, prespawned) == 2
	&& offsetof(client_t, spawned) == 3
	&& offsetof(client_t, begun) == 4
	&& offsetof(client_t, sendsignon) == 8
	&& offsetof(client_t, rate) == 12
	&& offsetof(client_t, rate_burstsize) == 16
	&& offsetof(client_t, connecttime) == 24
	&& offsetof(client_t, keepalivetime) == 32
	&& offsetof(client_t, netconnection) == 40
	&& offsetof(client_t, movesequence) == 48
	&& offsetof(client_t, movement_count) == 52
	&& offsetof(client_t, movement_highestsequence_seen) == 308
	&& offsetof(client_t, cmd) == 312
	&& offsetof(client_t, wishdir) == 456
	&& offsetof(client_t, edict) == 472
	&& offsetof(client_t, ping) == 480
	&& offsetof(client_t, clmovement_disabletimeout) == 488
	&& offsetof(client_t, clmovement_inputtimeout) == 496
	&& offsetof(client_t, spawn_parms) == 500
	&& offsetof(client_t, name) == 564
	&& offsetof(client_t, old_name) == 692
	&& offsetof(client_t, colors) == 820
	&& offsetof(client_t, old_colors) == 824
	&& offsetof(client_t, frags) == 828
	&& offsetof(client_t, old_frags) == 832
	&& offsetof(client_t, playermodel) == 836
	&& offsetof(client_t, old_model) == 964
	&& offsetof(client_t, playerskin) == 1092
	&& offsetof(client_t, old_skin) == 1220
	&& offsetof(client_t, netaddress) == 1348
	&& offsetof(client_t, visibletime) == 1476
	&& offsetof(client_t, csqcnumedicts) == 132548
	&& offsetof(client_t, csqcentityscope) == 132552
	&& offsetof(client_t, csqcentitysendflags) == 165320
	&& offsetof(client_t, csqcentityframehistory) == 296392
	&& offsetof(client_t, csqcentityframehistory_next) == 691656
	&& offsetof(client_t, csqcentityframe_lastreset) == 691660
	&& offsetof(client_t, nametime) == 691664
	&& offsetof(client_t, latestframenum) == 691668
	&& offsetof(client_t, weaponmodel) == 691672
	&& offsetof(client_t, weaponmodelindex) == 691800
	&& offsetof(client_t, clientcamera) == 691804
	&& offsetof(client_t, entitydatabase) == 691808
	&& offsetof(client_t, entitydatabase4) == 691816
	&& offsetof(client_t, entitydatabase5) == 691824
	&& offsetof(client_t, statsdeltabits) == 691832
	&& offsetof(client_t, stats) == 691864
	&& offsetof(client_t, unreliablemsg_data) == 692888
	&& offsetof(client_t, unreliablemsg) == 758424
	&& offsetof(client_t, unreliablemsg_splitpoints) == 758456
	&& offsetof(client_t, unreliablemsg_splitpoint) == 758460
	&& offsetof(client_t, download_file) == 774848
	&& offsetof(client_t, download_expectedposition) == 774856
	&& offsetof(client_t, download_started) == 774860
	&& offsetof(client_t, download_name) == 774861
	&& offsetof(client_t, download_deflate) == 774989
	&& offsetof(client_t, fixangle_angles_set) == 774990
	&& offsetof(client_t, fixangle_angles) == 774992
	&& offsetof(client_t, sv_demo_file) == 775008
	&& offsetof(client_t, num_skippedentityframes) == 775016
	&& offsetof(client_t, lastmovesequence) == 775020), "client_t differs from src/svsend/types.rs");
_Static_assert(ACTIVE_NETWORK == 1 && ACTIVE_SHARED == 2 && ss_loading == 0 && src_client == 0 && EFFECT_TOTAL == 36, "constants of src/svsend.rs");
_Static_assert(sizeof(sv_readstring) == 16384 && CL_MAX_USERCMDS == 128 && MAX_PACKETFRAGMENT == 1024 && MAX_ENTITYCLUSTERS == 16 && MAX_LEVELNETWORKEYES == 512 && PRVM_PROG_SERVER == 0, "constants of src/svsend");
_Static_assert(GAME_HIPNOTIC == 1 && GAME_ROGUE == 2 && GAME_QUOTH == 3 && GAME_NEXUIZ == 5 && GAME_TENEBRAE == 13 && GAME_VORETOURNAMENT == 32, "games of src/svsend.rs");
_Static_assert(PROTOCOL_DARKPLACES8 == 1 && PROTOCOL_DARKPLACES6 == 3 && PROTOCOL_DARKPLACES5 == 4 && PROTOCOL_DARKPLACES4 == 5 && PROTOCOL_DARKPLACES3 == 6 && PROTOCOL_DARKPLACES2 == 7 && PROTOCOL_DARKPLACES1 == 8 && PROTOCOL_QUAKEDP == 9 && PROTOCOL_NEHAHRAMOVIE == 10 && PROTOCOL_QUAKE == 11 && PROTOCOL_QUAKEWORLD == 12 && PROTOCOL_NEHAHRABJP == 13 && PROTOCOL_NEHAHRABJP2 == 14 && PROTOCOL_NEHAHRABJP3 == 15, "protocols of src/svsend.rs");

#endif
