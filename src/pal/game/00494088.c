/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005CE670. */
#include "common.h"

typedef int ParticleVector __attribute__((mode(TI)));

extern u8 *func_00491450(s32);
extern f32 func_00472EB8(f32, f32);
extern u8 *D_00270A18[];

void *func_00494088(const ParticleVector *position, const ParticleVector *velocity, s32 size, f32 duration, f32 verticalScale, f32 horizontalScale, u32 color, u32 state, s32 variant)
{
    u8 *particle = func_00491450(0x40);
    f32 *details;

    if (particle != NULL) {
        *(ParticleVector *)(particle + 0x10) = *position;
        particle[9] = 0x21;
        details = (f32 *)(particle + 0x20);
        particle[3] = variant ? 0x48 : 0x44;
        particle[1] = 0;
        particle[2] = D_00270A18[64][1];
        *(u32 *)(particle + 4) = color;
        *(f32 *)(particle + 0xC) = duration * 210000.0f;
        {
            f32 sample = func_00472EB8(0.0f, 255.0f);

            *(s16 *)(particle + 0xA) = size;
            particle[8] = (s32)sample;
        }
        *(ParticleVector *)details = *velocity;
        *(u32 *)(details + 6) = state;
        details[4] = verticalScale;
        do {
            details[5] = horizontalScale;
        } while (0);
    }
    return particle;
}
