/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void func_L01_004D9A80(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern f32 func_L01_004D98B0(u8 *);
extern s32 func_L01_00626740(void *, u8 *);
extern s32 func_L00_005A00F8(void);
extern s32 sound_play_class_on_moby(s32, s32, u8 *, s32);
extern s32 sound_play_class_at(s32, s32, u8 *, void *, s32);
extern void math_approach(f32 *, f32, f32);
extern void func_L01_004D96A0(u8 *, s32, f32);
extern void func_L01_004D94D0(u8 *, s32);
extern void func_004E1A58(u8 *, s32);

extern s32 game_state;

typedef struct {
    s32 f0[4];
    s32 f10[4];
    s32 f20[4];
    u8 pad30[8];
    u8 f38;
    u8 pad39;
    s16 duration_frames;
    f32 progress;
    s32 sound_handle;
} L01_4D9288_Vars;

/* Update of a moby with up to four moving parts: eases a 0..1 value towards the one
   func_L01_004D98B0 reports, at a speed set by the pvars, placing the parts and playing a sound
   while it changes. */
void func_L01_004D9288(u8 *moby) {
    L01_4D9288_Vars *vars = *(L01_4D9288_Vars **)(moby + 0xAC);

    switch (moby[0x20]) {
    case 0:
        func_L01_004D9A80(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        f32 target = func_L01_004D98B0(moby);
        s32 i;

        target = (target < 1.0f) ? target : 1.0f;
        target = (target > 0.0f) ? target : 0.0f;

        for (i = 0; i < 4; i++) {
            if (vars->f0[i] != -1 && vars->f10[i] != -1 && vars->f20[i] != -1 &&
                (vars->f38 != 0 || target <= 0.0f || target >= 1.0f) &&
                target != vars->progress) {
                f32 rate;
                f32 step;
                if (func_L01_00626740(NULL, moby) == 0) {
                    if (func_L00_005A00F8() != 0 || game_state == 1) {
                        vars->sound_handle = sound_play_class_on_moby(0, 0x114, moby, 0x1BE5);
                    } else {
                        vars->sound_handle = sound_play_class_at(0, 4, moby, moby + 0x10, 0x1BE5);
                    }
                }
                rate = (vars->duration_frames > 0) ? (f32)vars->duration_frames : 180.0f;
                step = __builtin_fabsf(target - vars->progress);
                step /= rate;
                step = (step > 0.0003f) ? step : 0.0003f;
                math_approach(&vars->progress, target, step);
                func_L01_004D96A0(moby, i, vars->progress);
                func_L01_004D94D0(moby, i);
            } else {
                func_004E1A58(moby, 1);
            }
        }
        break;
    }
    }
}
