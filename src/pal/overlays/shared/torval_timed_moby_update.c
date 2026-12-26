/* cflags: -fno-gcse */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void torval_timed_moby_init(u8 *);
extern void timer_tick_short(s16 *);
extern s32 challenge_check_result_ntsc(u8 *);
extern void moby_set_state(u8 *, u8, s32);
extern const char *text_get(s32);
extern void hud_popup_show_time_default(s32, s32, s32);

// Advance a Torval moby: set up state 0, step states 1 and 2, then show the timer string.
void torval_timed_moby_update(u8 *moby) {
    u8 *vars;
    s32 state;
    u8 *target;
    s32 mode;

    vars = *(u8 **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        torval_timed_moby_init(moby);
    }
    state = moby[0x20];
    if (state != 2) {
        if (state < 3) {
            if (state == 1 && (moby[0xBE] & 4) != 0) {
                target = moby;
                mode = 2;
                goto invoke;
            }
        }
    } else {
        timer_tick_short((s16 *)(vars + 0x76));
        if (challenge_check_result_ntsc(moby) != 0) {
            target = moby;
            mode = 3;
            goto invoke;
        }
    }
    goto show;
invoke:
    moby_set_state(target, mode, -1);
show:
    if (moby[0x20] >= 2) {
        hud_popup_show_time_default(0, (s32)text_get(0x255D), *(s16 *)(vars + 0x76));
    }
}
