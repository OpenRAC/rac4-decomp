#ifndef RAC4_PAL_PARTICLE_POOL_H
#define RAC4_PAL_PARTICLE_POOL_H

#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    f32 start;
    f32 end;
    f32 spin;
    f32 angle;
    s32 value;
    s32 pad34;
    u32 color;
    s32 life;
    s32 duration;
    void *owner;
    u8 pad48[8];
} Particle;

extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern f32 func_00472690(void);
extern f32 func_00472630(f32, f32);

#endif
