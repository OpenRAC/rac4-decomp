#include "common.h"
#include "names/levels.h"

void boss_moby_reset(void *object);
void moby_launch_forward(void *object, f32 x, f32 y);
void boss_moby_handle_anim_event(void);
void func_L00_005F6AE0(
    void *object,
    s32 mode,
    void (*callback)(void),
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 value
);
void moby_set_state_level(void *object, s32 state, s32 arg);

/* When the flag is zero, sets the moby up again, gives it the first two components of the vector
   divided by 60, registers its event callback and enters state 12. */
void cannon_boss_handle_message(void *moby, s32 flag, f32 *velocity)
{
    f32 seconds_per_frame;

    if (flag == 0) {
        boss_moby_reset(moby);

        seconds_per_frame = 0.0166666675f;

        moby_launch_forward(
            moby,
            velocity[0] * seconds_per_frame,
            velocity[1] * seconds_per_frame
        );

        func_L00_005F6AE0(
            moby,
            2,
            boss_moby_handle_anim_event,
            0,
            0,
            0,
            0.0f
        );

        moby_set_state_level(moby, 12, 3);
    }
}
