#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void func_L01_004E35D0(void *object);
void moby_launch_forward(void *object, f32 x, f32 y);
void func_L01_004E36C8(void);
void moby_start_action(
    void *object,
    s32 mode,
    void (*callback)(void),
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 value
);
void moby_set_state(void *object, s32 state, s32 arg);

/* When flag is zero, knocks the moby along the given vector (scaled by 1/60), starts action 2
   and sets state 7. */
void boss_moby_knock_back_l05(void *moby, s32 flag, f32 *velocity)
{
    f32 scale;

    if (flag == 0) {
        func_L01_004E35D0(moby);

        scale = 0.0166666675f;

        moby_launch_forward(
            moby,
            velocity[0] * scale,
            velocity[1] * scale
        );

        moby_start_action(
            moby,
            2,
            func_L01_004E36C8,
            0,
            0,
            0,
            0.0f
        );

        moby_set_state(moby, 0x7, 3);
    }
}
