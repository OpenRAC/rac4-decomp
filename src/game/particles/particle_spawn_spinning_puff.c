#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct {
    f32 unk00;
    f32 unk04;
    s32 unk08;
    f32 unk0C;
    f32 unk10;
    s32 unk14;
} S_467288_Sub;
typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s32 unk04;
    u8 unk08;
    u8 unk09;
    s16 unk0A;
    f32 unk0C;
    Vec4 unk10;
    S_467288_Sub sub;
} Particle;
typedef int s128_467510 __attribute__((mode(TI)));
typedef struct {
    s128_467510 q0;
    f32 f10;
    f32 f14;
    int f18;
} P_467510;
extern u8 *spinning_puff_particle_textures[];
extern f32 rand_range(f32, f32);
extern Particle *particle_alloc(s32 size);
extern s32 rand_below(s32);

/* Allocates a gray spinning puff particle (type 46) with a velocity, random starting angle and
   given size and lifetime. Returns it, or 0. From rac3-decomp's func_L01_0046ABC0. */
u8 *particle_spawn_spinning_puff(s128_467510 *position, s128_467510 *velocity, int life, f32 size, f32 g) {
    u8 *particle = ((u8 * (*)(s32))particle_alloc)(46);
    P_467510 *vars;
    if (particle != 0) {
        *(s128_467510 *)(particle + 0x10) = *position;
        vars = (P_467510 *)(particle + 0x20);
        *(u32 *)(particle + 4) = ((rand_below(10) + 38) << 24) | 0x808080;
        particle[9] = 33;
        particle[3] = 72;
        particle[1] = 1;
        particle[2] = *spinning_puff_particle_textures[0];
        *(s16 *)(particle + 10) = 5;
        *(f32 *)(particle + 12) = size * 210000.0f;
        vars->q0 = *velocity;
        vars->f10 = rand_range(0.0f, 256.0f);
        particle[8] = (int)vars->f10;
        vars->f14 = g;
        vars->f18 = life;
    }
    return particle;
}
