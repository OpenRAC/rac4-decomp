#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 mp_game_drain_queries(u8 *);
extern void mp_server_time_request(s32);
extern s32 mp_game_submit_join(u8 *, s32, char *, s32);
extern s32 net_connect_as_player(u8 *);
extern s32 net_connect_game(void);
extern s32 net_is_game_creator(void);
extern void mp_game_leave(u8 *);
extern void net_game_set_world_id(s32);
extern s32 mp_game_send_join_request(u8 *, s32, s32);
extern s32 mp_game_check_join_reply(u8 *);
extern s32 mp_game_request_player_refresh(u8 *);
extern char *libc_strcpy(void *, void *);
extern void voice_timer_start(s32);
extern void voice_set_team_channel_pal(s32);

/* Joins the multiplayer game: drains the pending game queries, runs the join steps, connects,
   and leaves the game again if any step fails. Returns nonzero on success. */
s32 mp_game_join(u8 *st, s32 id, char *str, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 *g;
    s32 ok;

    if (mp_game_drain_queries(st) == 0) {
        return 0;
    }
    g = (u8 *)&online_session_state_pal;
    mp_server_time_request(*(s32 *)((u8 *)mp_session_pal + 0x68));
    st[3] = 0;
    st[0x11] = 0;
    *(s32 *)(g + 0x124) = id;
    ok = mp_game_submit_join(st, id, str, arg4);
    if (ok != 0 && net_connect_as_player(st + 0x48) != 0) {
        ok = 0;
    }
    if (ok != 0) {
        *(s32 *)(g + 0x2C) = arg3;
        if (net_connect_game() != 0) {
            ok = 0;
        }
    }
    if (net_is_game_creator() != 0) {
        if (ok == 0) {
            mp_game_leave(st);
        }
        return ok;
    }
    if (ok != 0) {
        net_game_set_world_id(id);
        ok = mp_game_send_join_request(st, arg5, arg6);
        if (ok != 0) {
            ok = mp_game_check_join_reply(st);
            if (ok != 0 && st[0x12] == 0) {
                ok = mp_game_request_player_refresh(st);
            }
        }
    }
    if (str != 0) {
        libc_strcpy(&online_session_state_pal.region20.bytes[0x1BC], str);
    } else {
        online_session_state_pal.region20.bytes[0x1BC] = 0;
    }
    if (ok == 0) {
        mp_game_leave(st);
    } else {
        voice_timer_start(6);
        voice_set_team_channel_pal(1);
    }
    return ok;
}
