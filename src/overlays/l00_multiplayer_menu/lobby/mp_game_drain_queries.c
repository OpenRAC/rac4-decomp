#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_run_wait_update_callback(void);
extern s32 net_get_last_result(void);
extern u8 *mp_session;
extern u8 online_session_state_short[];

/* Blocks until the two pending game queries have finished, running the wait update. Gives up
   after 15001 ticks, or records error 0x38 on a network error; returns 1 if either wait ended
   without failure. */
s32 mp_game_drain_queries(u8 *game) {
    s32 first_ok = 1;
    s32 second_ok;
    s32 ok;
    u8 *lobby = mp_session;
    u8 *p;
    u8 *q;

    if (game[4] != 0) {
        q = online_session_state_short;
        do {
            if (net_get_last_result() != 0 || *(s32 *)(q + 0x2C4) != 0) {
                *(s32 *)(lobby + 0x10) = 0x38;
                if (*(s32 *)(lobby + 0x14) == 0) {
                    *(s32 *)(lobby + 0x14) = 0x38;
                }
                first_ok = 0;
            }
            lobby[0x1C] = 1;
            net_run_wait_update_callback();
            lobby[0x1C] = 0;
            if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(game + 0xC) < 0x3A99) {
                continue;
            }
            first_ok = 0;
            break;
        } while (game[4] != 0);
    }
    second_ok = 1;
    game[4] = 0;
    if (game[0x12] != 0) {
        p = online_session_state_short;
        do {
            if (net_get_last_result() != 0 || *(s32 *)(p + 0x2C4) != 0) {
                *(s32 *)(lobby + 0x10) = 0x38;
                if (*(s32 *)(lobby + 0x14) == 0) {
                    *(s32 *)(lobby + 0x14) = 0x38;
                }
                second_ok = 0;
            }
            lobby[0x1C] = 1;
            net_run_wait_update_callback();
            lobby[0x1C] = 0;
            if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(game + 0x18) < 0x3A99) {
                continue;
            }
            second_ok = 0;
            break;
        } while (game[0x12] != 0);
    }
    game[0x12] = 0;
    ok = 0;
    if (first_ok != 0 || second_ok != 0) {
        ok = 1;
    }
    return ok;
}
