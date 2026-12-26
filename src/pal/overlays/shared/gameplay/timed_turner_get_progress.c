#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x104];
    s32 turn_seconds;
    u8 pad108[0xC];
    s16 turn_frames_left;
    s16 back_frames_left;
    u8 pad118[0xC];
    s32 back_seconds;
} TimedTurnerVars;

typedef struct {
    u8 pad0[0x20];
    u8 moby_state;
    u8 pad21[0x8B];
    TimedTurnerVars *fAC;
} Moby;

/* Returns how far the turning moby has turned, from 0 at the start to 1 when fully turned, from
   its state and the frames left. */
f32 timed_turner_get_progress(Moby *moby) {
    TimedTurnerVars *vars = moby->fAC;

    if (moby->moby_state == 5 || moby->moby_state == 0 || moby->moby_state == 6) {
        return 0.0f;
    }
    if (moby->moby_state == 4) {
        return 1.0f;
    }
    if (moby->moby_state == 2 || moby->moby_state == 3) {
        if (vars->back_seconds == -1) {
            return (f32)vars->back_frames_left / (f32)(s32)((f32)vars->turn_seconds * 50.0f);
        }
        return (f32)vars->back_frames_left / (f32)(s32)((f32)vars->back_seconds * 50.0f);
    }
    if (moby->moby_state == 1) {
        return 1.0f - (f32)vars->turn_frames_left / (f32)(s32)((f32)vars->turn_seconds * 50.0f);
    }
    return 1.0f - (f32)vars->turn_frames_left / (f32)(s32)((f32)vars->turn_seconds * 50.0f);
}
