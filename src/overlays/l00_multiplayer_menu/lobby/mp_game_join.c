#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void libc_strcpy(void *, void *);
extern s32 net_connect_as_player(void *);
extern s32 net_connect_game(void);
extern void net_game_set_world_id(s32 val);
extern u8 net_is_game_creator(void);
extern void voice_timer_start(s32 arg0);
extern void voice_set_team_channel(s32);
extern s32 mp_game_submit_join(void *, s32, s32, s32);
extern s32 mp_game_send_join_request(void *, s32, s32);
extern s32 mp_game_check_join_reply(void *);
extern void mp_game_leave(void *);
extern s32 mp_game_request_player_refresh(void *);
extern s32 mp_game_drain_queries(void *);
extern void mp_server_time_request(s32);
extern void *mp_session;
extern u8 online_session_state_short[];
extern u8 mp_game_join_password[];

/* Joins the multiplayer game: drains the pending game queries, runs the join steps, connects,
   and leaves the game again if any step fails. Returns nonzero on success. */
s32 mp_game_join(u8 *game, s32 world_id, s32 password, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 ok;
    u8 *s4p;

    if (mp_game_drain_queries(game) == 0) {
        return 0;
    }
    s4p = online_session_state_short;
    mp_server_time_request(*(s32 *)((u8 *)mp_session + 0x68));
    game[3] = 0;
    game[0x11] = 0;
    *(s32 *)(s4p + 0x124) = world_id;
    ok = mp_game_submit_join(game, world_id, password, arg4);
    if (ok != 0) {
        ok = (net_connect_as_player(game + 0x48) != 0) ? 0 : ok;
        if (ok != 0) {
            *(s32 *)(s4p + 0x2C) = arg3;
            ok = (net_connect_game() != 0) ? 0 : ok;
        }
    }
    if (net_is_game_creator() != 0) {
        if (ok == 0) {
            mp_game_leave(game);
        }
        return ok;
    }
    if (ok != 0) {
        net_game_set_world_id(world_id);
        ok = mp_game_send_join_request(game, arg5, arg6);
        if (ok != 0) {
            ok = mp_game_check_join_reply(game);
            if (ok != 0 && game[0x12] == 0) {
                ok = mp_game_request_player_refresh(game);
            }
        }
    }
    if (password != 0) {
        libc_strcpy(mp_game_join_password, (void *)password);
    } else {
        online_session_state_short[0x1DC] = 0;
    }
    if (ok == 0) {
        mp_game_leave(game);
    } else {
        voice_timer_start(6);
        voice_set_team_channel(1);
    }
    return ok;
}
