#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *particle_alloc(s32);
extern u8 random_next_int(void);
extern u8 *smoke_puff_particle_textures[];

typedef int Q128 __attribute__((mode(TI)));

/* Allocates a smoke puff particle (type 4) at a position with a velocity, two colors and a
   lifetime; additive picks additive drawing. Returns it, or 0. */
u8 *particle_spawn_smoke_puff(Q128 *position, Q128 *velocity, s32 color, s32 end_color, s32 life, s32 arg5, s32 arg6, s32 additive) {
    u8 *particle;
    u8 *vars;
    u8 c;

    particle = particle_alloc(4);
    if (particle != 0) {
        *(Q128 *)(particle + 0x10) = *position;
        particle[9] = 0xA4;
        *(s32 *)(particle + 4) = color;
        if (additive != 0) {
            particle[3] = 0x48;
        } else {
            particle[3] = 0x44;
        }
        particle[1] = 0;
        c = *smoke_puff_particle_textures[0];
        particle[2] = c;
        particle[8] = random_next_int();
        vars = particle + 0x20;
        *(s32 *)(particle + 0xC) = 0;
        *(Q128 *)(particle + 0x10) = *position;
        *(Q128 *)(particle + 0x20) = *velocity;
        *(s16 *)(particle + 0xA) = life;
        *(s32 *)(vars + 0x1C) = life;
        *(s32 *)(vars + 0x10) = color;
        *(s32 *)(vars + 0x14) = end_color;
        *(s16 *)(vars + 0x18) = arg6;
        *(s16 *)(vars + 0x1A) = arg5;
    }
    return particle;
}
