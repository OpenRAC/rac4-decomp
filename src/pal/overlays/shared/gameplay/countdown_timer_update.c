#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

const char *text_get(s32 id);
void func_00474368(void *object, s32 state, s32 animation);
void hud_popup_show_time_default(s32 a0, s32 a1, s32 a2);

s32 timer_tick_pal(void *);                             /* extern */
extern s32 challenge_result;

/* Update of a countdown: converts the duration in seconds to frames, then counts it down while
   showing text 0x255D, and sets a global to 2 when time runs out. Ends early if that global is
   already set. */
void countdown_timer_update(void *moby) {
    u8 state;
    void *vars;

    state = (*(u8 *)((s8 *)(moby) + (0x20)));
    vars = (*(void **)((s8 *)(moby) + (0xAC)));
    switch (state) {                              /* irregular */
    case 0:
        (*(s32 *)((s8 *)(vars) + (4))) = (s32) ((f32) (*(s32 *)((s8 *)(vars) + (0))) * 50.0f);
        func_00474368(moby, 1, -1);
        return;
    case 1:
        if (challenge_result != 0) {
            func_00474368(moby, 2, -1);
            return;
        }
        if (timer_tick_pal(vars + 4) != 0) {
            challenge_result = 2;
            func_00474368(moby, 2, -1);
        }
        hud_popup_show_time_default(0, (s32)text_get(0x255D), (*(s32 *)((s8 *)(vars) + (4))));
        return;
    }
}
