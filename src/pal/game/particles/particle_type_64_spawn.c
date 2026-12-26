/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005CE670. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int ParticleVector __attribute__((mode(TI)));

extern u8 *particle_alloc(s32);
extern f32 rand_range_pal(f32, f32);
extern u8 *particle_texture_lists[];

/* Allocates a particle of type 64 and fills its position, velocity, color, size, lifetime and
   two scales; variant picks additive drawing. Returns it, or null. */
void *particle_type_64_spawn(const ParticleVector *position, const ParticleVector *velocity, s32 life, f32 point_size, f32 verticalScale, f32 horizontalScale, u32 color, u32 state, s32 additive)
{
    u8 *particle = particle_alloc(0x40);
    f32 *vars;

    if (particle != NULL) {
        *(ParticleVector *)(particle + 0x10) = *position;
        particle[9] = 0x21;
        vars = (f32 *)(particle + 0x20);
        particle[3] = additive ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = particle_texture_lists[64][1];
        *(u32 *)(particle + 4) = color;
        *(f32 *)(particle + 0xC) = point_size * 210000.0f;
        {
            f32 sample = rand_range_pal(0.0f, 255.0f);

            *(s16 *)(particle + 0xA) = life;
            particle[8] = (s32)sample;
        }
        *(ParticleVector *)vars = *velocity;
        *(u32 *)(vars + 6) = state;
        vars[4] = verticalScale;
        do {
            vars[5] = horizontalScale;
        } while (0);
    }
    return particle;
}
