#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 turn_seconds;
    u8 pad108[0xC];
    s16 turn_frames_left;
    s16 back_frames_left;
    u8 pad118[0xC];
    s32 back_seconds;
} Sub4D8E10;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Sub4D8E10 *fAC;
} Obj4D8E10;

/* Returns how far the turning moby has turned, from 0 at the start to 1 when fully turned, from
   its state and the frames left. */
f32 func_L01_004DAD90(Obj4D8E10 *moby) {
    Sub4D8E10 *vars = moby->fAC;

    if (moby->f20 == 5 || moby->f20 == 0 || moby->f20 == 6) {
        return 0.0f;
    }
    if (moby->f20 == 4) {
        return 1.0f;
    }
    if (moby->f20 == 2 || moby->f20 == 3) {
        if (vars->back_seconds == -1) {
            return (f32)vars->back_frames_left / (f32)(s32)((f32)vars->turn_seconds * 50.0f);
        }
        return (f32)vars->back_frames_left / (f32)(s32)((f32)vars->back_seconds * 50.0f);
    }
    if (moby->f20 == 1) {
        return 1.0f - (f32)vars->turn_frames_left / (f32)(s32)((f32)vars->turn_seconds * 50.0f);
    }
    return 1.0f - (f32)vars->turn_frames_left / (f32)(s32)((f32)vars->turn_seconds * 50.0f);
}
