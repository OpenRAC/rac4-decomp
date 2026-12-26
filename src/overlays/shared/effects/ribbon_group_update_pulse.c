/* cflags: -ffast-math */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 func_L00_005B75E0(void *, s32, f32);
extern void func_L00_005BADE8(void *, void *, s32, void *, f32);
extern s32 game_frame_count;

/* For every member of the set that is not stopped, works out a phase from the frame count,
   evaluates func_L00_005B75E0 there, scales and clamps the result and applies it with
   func_L00_005BADE8. */
void ribbon_group_update_pulse(void *arg0, u8 *set, void *arg2) {
    s32 i;
    s32 step = *(s32 *)set / *(s32 *)(set + 0xA4);

    for (i = 0; i < *(s32 *)(set + 0xA4); i++) {
        u8 *item = ((u8 **)(set + 0x10))[i];
        if (item[0xB] == 0) {
            s32 period = *(s32 *)set;
            f32 phase = ((f32)((game_frame_count + *(s32 *)(set + 4) + i * step) % period) / (f32)period) * *(f32 *)(set + 0x90);
            f32 value = func_L00_005B75E0(arg0, *(s32 *)(set + 8), phase) * *(f32 *)(set + 0x94) + *(f32 *)(set + 0x98);
            value = value > *(f32 *)(set + 0xA0) ? *(f32 *)(set + 0xA0) : value;
            value = value < *(f32 *)(set + 0x9C) ? *(f32 *)(set + 0x9C) : value;
            func_L00_005BADE8(arg0, item, 0, arg2, value);
        }
    }
}
