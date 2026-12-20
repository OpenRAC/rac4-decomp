#ifndef PAL_PARTICLE_TABLE_H
#define PAL_PARTICLE_TABLE_H

#include "vu0.h"

typedef struct {
    u8 pad00[0x164];
    u8 *sprite;
    u8 pad168[0x1A0 - 0x168];
    u8 *x1A0;
    u8 pad1A4[0x1F0 - 0x1A4];
    u8 *x1F0;
} PalParticleTable;

extern PalParticleTable D_00298A58;
extern u8 *func_00494418(vu0_q *position, vu0_q *velocity, s32 life, s32 color,
                         s32 spin, s32 alpha, s32 flags, f32 size, f32 grow, f32 fade, s32 mode);

#endif
