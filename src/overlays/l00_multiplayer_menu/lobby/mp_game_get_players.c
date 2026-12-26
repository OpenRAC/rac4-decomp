#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern char *libc_strcpy(char *, char *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 func_1ED6E48(u8 *obj, s32 arg1, s32 arg2);
extern s32 net_request_check_timeout(void *, s32);
extern void net_forward_game_get_players_reply(void);
extern void *mp_session;
extern u16 mp_game_request_header[];
extern u8 online_session_state_short[];

/* Requests the player list for game arg1, waits for the reply and returns the entry array with
   its count in arg2, or 0 on failure. */
void *mp_game_get_players(u8 *game, s32 game_id, s32 *count_out) {
    u8 sp[0x30];
    u8 *lobby;
    u8 *tab;
    void *players;
    s32 ok;
    s32 one;
    s32 status;
    s32 error;

    lobby = mp_session;
    *(s32 *)(game + 0x1B00) = 0;
    *(u16 *)sp = mp_game_request_header[0];
    libc_strcpy((char *)sp + 0x15, *(char **)(lobby + 0x64));
    *(s32 *)(sp + 0x28) = game_id;
    game[0x20] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(func_1ED6E48(sp, (s32)net_forward_game_get_players_reply, 0));
    tab = online_session_state_short;
    ok = 1;
    one = 1;
    while (game[0x20] != 0) {
        if (net_get_last_result() != 0 || *(s32 *)(tab + 0x2C4) != 0) {
            *(s32 *)(lobby + 0x10) = 0x39;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x39;
            }
            ok = 0;
        }
        lobby[0x1C] = one;
        net_run_wait_update_callback();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) != 0) {
            continue;
        }
        ok = 0;
        break;
    }
    lobby[0] = 0;
    game[0x20] = 0;
    status = *(s32 *)(game + 0x24);
    if (status == 1) {
        *(s32 *)(game + 0x1B00) = 0;
    } else {
        if (status == -0x3DF || status == -0x3D1) {
            error = 0x3F;
        } else if (status < 0) {
            error = 0x39;
        } else {
            goto done;
        }
        *(s32 *)(lobby + 0x10) = error;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = error;
        }
        ok = 0;
    }
done:
    players = 0;
    *count_out = 0;
    if (ok != 0) {
        players = game + 0x1B04;
        *count_out = *(s32 *)(game + 0x1B00);
    }
    return players;
}
