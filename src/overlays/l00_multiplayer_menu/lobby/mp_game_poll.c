#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 mp_game_request_info_refresh(void *);
extern s32 mp_game_request_player_refresh(void *);
extern u8 *mp_session;

/* Per-frame update of the game queries: fails a pending request after 15001 ticks (error 2) and
   re-sends the automatic ones when their interval has passed. Returns 0 on a timeout or a failed
   resend. */
s32 mp_game_poll(void *game) {
    u8 *query = game;
    u8 *lobby = mp_session;
    s32 ok = 1;

    if (query[0x12] != 0) {
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(query + 0x18) >= 0x3A99) {
            *(s32 *)(lobby + 0x10) = 2;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 2;
            }
            query[0x12] = 0;
            mp_game_request_player_refresh(query);
            ok = 0;
        }
    } else if (query[0x13] != 0 && *(s32 *)(query + 0x14) < (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(query + 0x18)) {
        ok = mp_game_request_player_refresh(query);
    }
    if (query[0x4] != 0) {
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(query + 0xC) >= 0x3A99) {
            *(s32 *)(lobby + 0x10) = 2;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 2;
            }
            query[0x4] = 0;
            ok = 0;
            mp_game_request_info_refresh(query);
        }
    } else if (query[0x5] != 0 && *(s32 *)(query + 0x8) < (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)(query + 0xC)) {
        ok = mp_game_request_info_refresh(query);
    }
    return ok;
}
