#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game_data.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern void vu0_dma_send_chain_and_wait(void *);
extern void net_clock_sync();
extern void net_frame_clock_advance(void);
extern void net_set_last_result(s32 val);
extern s32 net_set_last_result_pal(void);
extern s32 net_request_player_report(s32 arg0, void *arg1);
extern s32 net_request_game_report_pal(s32 value);
extern void net_upload_skill_record(void *arg0, s32 arg1);
extern void net_reset_report_timers(void);
extern void net_player_records_release_all(void);
extern s32 net_game_set_world_id(void);
extern u8 net_lobby_has_connection_ntsc(void);
extern s32 net_lobby_has_connection(void);
extern u8 net_lobby_clear_connected(void);
extern u8 net_set_game_creator(void);
extern void voice_chat_update(void);
extern void voice_end_frame(void);
extern void func_00162740(void);
extern s32 dme_update(void);
extern s32 dme_get_poll_status(s32 arg0);
extern s32 net_get_session_key(s8 *arg0);
extern s32 net_lobby_update(void);
extern s32 net_lobby_update_with_disconnect_wait(void);
extern s32 net_lobby_update_resolve_only(void);
extern s32 net_send_request_1_1b(u8 *obj, s32 arg1, s32 arg2);
extern void net_on_time_reply();
extern s32 D_0010F1E0[];
extern s32 D_001170D0[];
extern s32 D_0021E298;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 net_player_record_count;
extern u8 net_time_request_pending;

struct Ent {
    s32 key;
    s32 val;
};

struct Info {
    s32 size;
    struct Ent e[4];
    s32 last;
};

struct OnlineSessionState {
    s32 connection_stage;
    u8 p0[4];
    s32 connection;
    s32 second_connection;
    u8 p1[0xC];
    s32 client_count;
    u8 p2[0x140];
    u8 player_report[0xB8];
    s32 server_time;
    s32 last_server_time;
    u8 p3[5];
    u8 f225;
    u8 p4[0x2A];
    u8 is_host;
    u8 p5[3];
    s32 host_client_id;
    s32 local_match;
    s32 f25C;
    u8 p6[5];
    u8 f265;
    u8 p7[0x5E];
    s32 last_error_code;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    u8 f2D4;
    u8 p8;
    u8 f2D6;
    u8 p9[0x1A9];
    u8 report_requested;
    u8 p10[3];
    s32 last_report_time;
    u8 game_report_requested;
    u8 p11[3];
    s32 last_game_report_time;
    u8 p12[0x1B0];
    s32 f640;
    u8 p13[0x5C];
    s32 slot_last_heard_times[8];
    u8 p14[8];
    u8 host_silent;
    u8 client_slots[0x12B];
    s32 last_clock_change_time;
    u8 p15[0xE88];
    u8 f1680;
};
extern struct OnlineSessionState online_session_state;

s32 D_0021E024__pal = 0;
s32 net_update_frame_count = 0;

/* Per-frame network update once the state is 5 or more: pumps the connection, sends due reports,
   advances the millisecond clock at offset 0x218, flags a host silent for over 1200 ms and
   requests a time sync about once a second. Always returns 0. */
s32 net_update(void) {
    struct Info info;
    s32 i;
    s32 old_time;
    s32 v1;
    s32 a1;
    s32 frame_count;
    s32 last;

    if (online_session_state.connection_stage < 5) {
        return 0;
    }
    {
        if (online_session_state.f1680 != 0) {
            net_frame_clock_advance();
            return 0;
        } else {
            if (net_player_record_count != 0) {
                net_player_records_release_all();
            }
            if (D_0021E024__pal != 0) {
                D_0021E024__pal = 0;
            }
            old_time = online_session_state.server_time;
            if (online_session_state.f2D4 != 0) {
                net_clock_sync();
                if (online_session_state.f2D6 != 0) {
                    net_set_last_result(net_lobby_update_with_disconnect_wait());
                    net_set_last_result_pal();
                } else {
                    if (net_set_game_creator() != 0) {
                        net_set_last_result(net_lobby_update_resolve_only());
                    } else {
                        net_set_last_result(net_lobby_update());
                    }
                    net_set_last_result_pal();
                }
                if ((net_lobby_has_connection_ntsc() != 0) && (net_game_set_world_id() != -1)) {
                    if ((online_session_state.server_time >= (online_session_state.last_report_time + 0x3A98)) || (online_session_state.report_requested != 0)) {
                        net_request_player_report(online_session_state.server_time, online_session_state.player_report);
                    }
                    if ((net_lobby_clear_connected() != 0) && (online_session_state.connection_stage >= 7) && ((online_session_state.server_time >= (online_session_state.last_game_report_time + 0x3A98)) || (online_session_state.game_report_requested != 0))) {
                        net_request_game_report_pal(online_session_state.server_time);
                    }
                } else {
                    if (online_session_state.report_requested != 0) {
                        net_upload_skill_record(online_session_state.player_report, 0);
                        online_session_state.report_requested = 0;
                    }
                    net_reset_report_timers();
                }
                if (net_set_game_creator() != 0) {
                    voice_end_frame();
                    net_lobby_has_connection();
                    online_session_state.last_error_code = 0;
                    info.size = 0x28;
                    dme_get_poll_status((s32)&info);
                    for (i = 0; i < 4; i++) {
                        v1 = info.e[i].val;
                        a1 = info.e[i].key;
                        if (v1 != 0) {
                            if (online_session_state.connection == a1) {
                                online_session_state.last_error_code = v1;
                                online_session_state.f2CC = v1;
                            } else if (online_session_state.second_connection == a1) {
                                online_session_state.last_error_code = v1;
                                online_session_state.f2C8 = v1;
                            }
                            online_session_state.f2D0 = online_session_state.f2D0 + 1;
                        }
                    }
                    last = info.last;
                    if (last != 0) {
                        online_session_state.last_error_code = last;
                    }
                    if (online_session_state.last_error_code == 0) {
                        online_session_state.f2D0 = 0;
                    }
                    func_00162740();
                }
            } else {
                net_clock_sync();
                voice_end_frame();
                if ((is_online_game != 0) || (D_0021EE58 != 0)) {
                    if ((online_session_state.f25C == 0) && ((D_0021E298 <= 0) || ((u32)(D_0021E298 - 0x29) < 0x28) || (D_0021E298 == 0x1A0A) || (D_0021E298 == 0x25EC))) {
                        dme_update();
                    }
                }
                func_00162740();
            }
            if ((online_session_state.local_match == 0) && (online_session_state.server_time <= online_session_state.last_server_time)) {
                if (online_session_state.f640 < 0xF0) {
                    online_session_state.f640 = online_session_state.f640 + 1;
                }
            } else {
                online_session_state.f640 = online_session_state.f640 - 1;
                if (online_session_state.f640 < 0) {
                    online_session_state.f640 = 0;
                }
            }
            online_session_state.last_server_time = online_session_state.server_time;
            if ((online_session_state.local_match != 0) || (online_session_state.f640 >= 0x79)) {
                frame_count = net_update_frame_count + 1;
                net_update_frame_count = frame_count;
                online_session_state.server_time = old_time + 20;
            }
            if (online_session_state.connection != 0) {
                if (online_session_state.connection_stage >= 0xA) {
                    if ((online_session_state.local_match == 0) && (online_session_state.client_count >= 2) && (online_session_state.is_host == 0) &&
                        ((online_session_state.server_time - online_session_state.slot_last_heard_times[*((u8 *)&online_session_state + online_session_state.host_client_id + 0x6C9)]) >= 0x4B1)) {
                        online_session_state.host_silent = 1;
                    } else {
                        online_session_state.host_silent = 0;
                    }
                    if ((online_session_state.local_match == 0) && (online_session_state.client_count >= 2) && (D_0021E298 != 0) &&
                        (online_session_state.last_clock_change_time < (online_session_state.server_time - 0x3E8))) {
                        if (net_time_request_pending == 0) {
                            *(u8 *)&info = 0;
                            net_get_session_key((s8 *)&info + 0x15);
                            if (net_send_request_1_1b((u8 *)&info, (s32)net_on_time_reply, 0) == 0) {
                                net_time_request_pending = 1;
                            }
                        } else {
                            goto blk79;
                        }
                    } else {
blk79:
                        if ((online_session_state.server_time - 0x3E8) < online_session_state.last_clock_change_time) {
                            net_time_request_pending = 0;
                        }
                    }
                }
            }
            if (online_session_state.f265 != 0) {
                voice_chat_update();
            }
            if (online_session_state.f225 != 0) {
                vu0_dma_send_chain_and_wait(D_0010F1E0);
                vu0_dma_send_chain_and_wait(D_001170D0);
                online_session_state.f225 = 0;
            }
        }
    }
    return 0;
}
