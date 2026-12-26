/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *D_00298AC4[];
extern u8 *D_00298ADC[];

/* Spawns a spark particle at pos with the given start and end size factors and lifetime. A
   shrinking spark gets a random upward speed and more opacity; a non-zero color replaces the
   default texture and style. */
void spark_particle_spawn(vu0_q pos, vu0_q velocity, f32 start_size, f32 end_size, s32 lifetime, s32 color)
{
    f32 size;
    s32 alpha;
    u8 *particle;

    if (end_size < start_size) {
        f32 up_speed;
        alpha = 0x7F;
        size = rand_range(15.0f, 25.0f) * 0.00027777778f;
        up_speed = rand_range(1.0f, 6.0f) * 0.016666668f;
        {
            vu0_q h;
            __asm__("qmtc2 %2, %1\n\tvaddx.z %0, %0, %1x" : "+j"(velocity), "=&j"(h) : "r"((s64)*(s32 *)&up_speed));
        }
    } else {
        alpha = 0x40;
        size = rand_range(15.0f, 25.0f) * 0.00027777778f;
    }
    particle = particle_spawn_falling_flame(&pos, &velocity, lifetime, 0x808080, rand_int(-2, 4), alpha, 0, 0, start_size * 3.0f * 210000.0f, end_size * 3.0f * 210000.0f, size);
    if (particle) {
        if (color) {
            *(s32 *)(particle + 4) = color;
            particle[2] = D_00298ADC[0][3];
        } else {
            particle[2] = D_00298AC4[0][4];
            particle[3] = 0x48;
        }
    }
}