/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_00221388;
extern u8 joint_transform_valid_pal;
extern u128 D_00222560[];

extern s32 moby_is_dead_or_excluded_pal(void *);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_004519F0(void *, void *, void *, void *, u8, s16, s32);
extern void matrix_get_euler_angles_pal(u128 *, u8 *);
extern void moby_spawn_rising_sparks(u8 *, u8 *, f32, f32);
extern s32 timer_tick_short(s16 *);

void moby_timed_attachment_update(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, s32 arg4) {
    s32 first;
    f32 a;
    f32 b;

    if (moby_is_dead_or_excluded_pal(*(void **)(arg1 + 0x30)) != 0) {
        *(s32 *)(arg1 + 0x30) = 0;
        if (arg0[0x20] != arg3) {
            func_00474368(arg0, arg3, -1);
        }
        return;
    }
    if (arg2 < 0) {
        if (func_004519F0(&D_00221388, *(void **)(arg1 + 0x30), arg0 + 0x10, arg1, arg1[0x3E], *(s16 *)(arg1 + 0x38), 1) == 0) {
            func_00474368(arg0, arg3, -1);
        }
        if (joint_transform_valid_pal != 0) {
            matrix_get_euler_angles_pal(D_00222560, arg0 + 0xF0);
        }
        return;
    }
    if ((arg0[0xBE] ^ 1) & 1) {
        arg0[0xBE] |= 1;
        first = 1;
    } else {
        first = 0;
    }
    if (first && *(s16 *)(arg1 + 0x3A) <= 0) {
        *(s16 *)(arg1 + 0x3C) = 0;
        *(s16 *)(arg1 + 0x3A) = (arg2 * 5 + 2) / 6;
    }
    if (func_004519F0(&D_00221388, *(void **)(arg1 + 0x30), arg0 + 0x10, arg1, arg1[0x3E], *(s16 *)(arg1 + 0x38), 1) == 0) {
        func_00474368(arg0, arg3, -1);
        return;
    }
    if (joint_transform_valid_pal != 0) {
        matrix_get_euler_angles_pal(D_00222560, arg0 + 0xF0);
    }
    a = 1.0f - (f32)*(s16 *)(arg1 + 0x3A) / (f32)arg2;
    b = *(f32 *)(*(u8 **)(arg1 + 0x30) + 0xC) * 0.00048828125f;
    if (arg4 != 0) {
        moby_spawn_rising_sparks(arg0, arg1, a, b);
    }
    if (timer_tick_short((s16 *)(arg1 + 0x3A)) != 0) {
        func_00474368(arg0, arg3, -1);
    }
}
