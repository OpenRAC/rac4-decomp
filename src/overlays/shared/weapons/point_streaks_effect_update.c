#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, void *);
extern s32 timer_tick_byte_unclamped(void *);
extern void func_L00_005DD4A0(void *);
extern void point_streaks_queue_early_draw(void *);
extern void moby_set_state_level(void *, s32, s32);
extern s32 draw_callbacks[];
extern void moby_point_streaks_draw(void);

// State machine on the state byte at +0x20. State 0 runs `point_streaks_queue_early_draw` and
// `timer_tick_byte_unclamped` on +0xF0, then falls into state 1, which registers
// `moby_point_streaks_draw` and moves to state 2 when `timer_tick_byte_unclamped` on +0xF2 returns
// nonzero. State 2 runs func_L00_005DD4A0.
void point_streaks_effect_update(u8 *object) {
    u8 state = object[0x20];
    u8 *linked = *(u8 **)(object + 0xAC);
    void *callback;
    void *table;
    switch (state) {
    case 0:
        point_streaks_queue_early_draw(object);
        timer_tick_byte_unclamped(linked + 0xF0);
        /* fall through */
    case 1:
        callback = moby_point_streaks_draw;
        table = draw_callbacks;
        func_L00_005B0038(table, callback, object);
        if (timer_tick_byte_unclamped(linked + 0xF2) != 0)
            moby_set_state_level(object, 2, -1);
        return;
    case 2:
        func_L00_005DD4A0(object);
        break;
    }
}
