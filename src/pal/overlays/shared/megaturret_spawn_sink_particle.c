/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 water_surface_height(vu0_q, vu0_q *);
extern u8 *particle_spawn_over_floor(vu0_q *pos, f32 *vel, s32 arg2, f32 scale, f32 height);

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    vu0_q *fAC;
} Type1;

// One time in four, spawns a particle at the object's position, moving along fAC scaled by 0.25.
void megaturret_spawn_sink_particle(Type1 *obj)
{
    vu0_q *dir = obj->fAC;
    vu0_q vel;
    vu0_q scale;
    f32 height;

    if (rand_below(4) == 0) {
        height = water_surface_height(obj->f10, &vel);
        __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(0x3E800000)); /* 0.25f */
        __asm__("vmulx.xyz %0, %1, %2x" : "=j"(vel) : "0"(*dir), "j"(scale));
        particle_spawn_over_floor(&obj->f10, (f32 *)&vel, 0x88A0A0A0, rand_range(0.05f, 0.1f) * 210000.0f, height);
    }
}
