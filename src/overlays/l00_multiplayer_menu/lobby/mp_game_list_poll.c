#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 mp_game_list_request_refresh(u8 *arg0);

/* Per-frame update of the game list: fails a pending refresh after 15001 ticks, or starts a new
   one when the automatic refresh interval has passed. Returns 0 on failure. */
s32 mp_game_list_poll(u8 *list) {
    s32 ok = 1;
    s32 due;

    if (list[0x20] == 0) {
        if (list[0x14] != 0) {
            s32 now = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
            due = 1;
            if (*(s32 *)(list + 0x24) >= 0) {
                due = ((now - *(s32 *)(list + 0x24)) < *(s32 *)(list + 0x18)) ? 0 : ok;
            }
            if (due != 0) {
                ok = mp_game_list_request_refresh(list);
            }
        }
    } else {
        s32 now = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        if ((now - *(s32 *)(list + 0x24)) >= 0x3A99) {
            list[0x20] = 0;
            ok = 0;
            mp_game_list_request_refresh(list);
        }
    }
    return ok;
}
