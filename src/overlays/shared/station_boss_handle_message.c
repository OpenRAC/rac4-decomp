#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void station_boss_revive(void *object);
void moby_launch_forward(void *object, f32 x, f32 y);
void station_boss_action_callback(void);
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

/* For message 0: prepares the moby, sends it off at the vector's x and y speed (per second,
   divided by 60), starts action 2 and sets state 0x18. */
void station_boss_handle_message(void *moby, s32 message, f32 *velocity)
{
    f32 scale;

    if (message == 0) {
        station_boss_revive(moby);

        scale = 0.0166666675f;

        moby_launch_forward(
            moby,
            velocity[0] * scale,
            velocity[1] * scale
        );

        moby_start_action(
            moby,
            2,
            station_boss_action_callback,
            0,
            0,
            0,
            0.0f
        );

        moby_set_state(moby, 0x18, 0x6);
    }
}
