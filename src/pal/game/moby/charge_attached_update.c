#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 moby_is_dead_or_excluded_pal(void *);
extern void func_00474368(u8 *, s32, s32);
extern void moby_move_toward_link_spot(u8 *, u8 *);
extern void sparks_spray_from_target(u8 *, f32, f32);
extern s32 moby_shapes_find_point_by_value(u128, u8 *);
extern void sound_play_class_at(s32, s32, u8 *, s32, s32);
extern s32 timer_tick_short(s16 *);

void charge_attached_update(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 first;

    if (moby_is_dead_or_excluded_pal(*(void **)(arg1 + 0x30)) != 0) {
        *(s32 *)(arg1 + 0x30) = 0;
        func_00474368(arg0, arg5, -1);
        return;
    }
    if ((arg0[0xBE] ^ 1) & 1) {
        arg0[0xBE] |= 1;
        first = 1;
    } else {
        first = 0;
    }
    if (first) {
        *(s16 *)(arg1 + 0x3C) = 0;
        *(s16 *)(arg1 + 0x3A) = (arg2 * 5 + 2) / 6;
    }
    moby_move_toward_link_spot(arg0, arg1);
    if (arg6 != 0) {
        sparks_spray_from_target(arg0, 0.0f, 1.0f);
    }
    if (moby_shapes_find_point_by_value(*(u128 *)(arg0 + 0x10), arg1) != 0) {
        func_00474368(arg0, arg4, -1);
        sound_play_class_at(0, 0, arg0, 0, 0x24F0);
    }
    if (timer_tick_short((s16 *)(arg1 + 0x3A)) != 0) {
        func_00474368(arg0, arg5, -1);
    }
}
