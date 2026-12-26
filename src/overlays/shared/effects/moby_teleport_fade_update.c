/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/levels.h"

typedef int q128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    q128 position;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0xF0 - 0x24];
    q128 rotation;
} Moby;

extern s32 timer_tick_short(s16 *);
extern s32 moby_emit_volume_particles(Moby *, s32, s32);

s32 moby_teleport_fade_update(Moby *moby, s16 *timer, s16 *phase, q128 *position, q128 *rotation, s32 fadeOut, s32 fadeIn, s32 frames, s32 argA, s32 argB) STACK_ARGS;

/* Fades a moby out until the timer runs out, moves it, then fades it back in. */
s32 moby_teleport_fade_update(Moby *moby, s16 *timer, s16 *phase, q128 *position, q128 *rotation,
                      s32 fadeOut, s32 fadeIn, s32 frames, s32 argA, s32 argB)
{
    if (moby == 0)
        return 0;
    if (*phase == 2) {
        moby->opacity = 0x80;
        return 0;
    }
    if (*phase == 0) {
        if (timer_tick_short(timer) == 0) {
            moby->opacity -= fadeOut;
            if (moby_emit_volume_particles(moby, argA, argB) == 0)
                *phase = 2;
        } else {
            *phase = 1;
            moby->opacity = 0;
            *timer = frames;
            moby->position = *position;
            moby->rotation = *rotation;
        }
    } else if (*phase == 1) {
        if (timer_tick_short(timer) == 0) {
            moby->opacity += fadeIn;
            moby->opacity = moby->opacity > 0x80 ? 0x80 : moby->opacity;
            if (moby_emit_volume_particles(moby, argA, argB) == 0)
                *phase = 2;
        } else {
            moby->opacity = 0x80;
            *phase = 2;
        }
    }
    return 1;
}
