#include "common.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[80];
    u8 *p50;
    u8 pad54[1136 - 84];
} S_3FB828;
extern S_3FB828 cameras[];
extern u8 *func_0043AB10(s32 a0, s32 a1);

/* Sets two values in the pvars of a player's class 5 camera, using the current camera if it
   already is one. From rac3-decomp's func_L04_003FDBF0. */
void func_L01_00522CC0(s32 player, f32 first_value, f32 second_value) {
    S_3FB828 *camera = &cameras[player];
    u8 *p;
    if (*(s16 *)(camera->p50 + 134) != 5) {
        p = func_0043AB10(player, 5);
    } else {
        p = camera->p50;
    }
    p = *(u8 **)(p + 112) + 224;
    *(f32 *)(p + 68) = first_value;
    *(f32 *)(p + 72) = second_value;
}
