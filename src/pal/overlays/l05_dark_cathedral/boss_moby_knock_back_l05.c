#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void func_L01_004E5570(u8 *);
extern void moby_launch_forward(u8 *, f32, f32);
extern void moby_start_action_pal(u8 *, s32, void *, s32, s32, s32, f32);
extern void func_00474368(u8 *, s32, s32);
extern void func_L05_004DD450(void);

// When arg1 is 0: calls func_L01_004E5570, `moby_launch_forward` with the two floats at arg2
// times 0.02, registers func_L05_004DD450 through `moby_start_action_pal` and sets state 7, 3.
void boss_moby_knock_back_l05(u8 *arg0, s32 arg1, f32 *arg2) {
    if (arg1 == 0) {
        func_L01_004E5570(arg0);
        moby_launch_forward(arg0, arg2[0] * 0.020000001f, arg2[1] * 0.020000001f);
        moby_start_action_pal(arg0, 2, (void *)func_L05_004DD450, 0, 0, 0, 0.0f);
        func_00474368(arg0, 7, 3);
    }
}
