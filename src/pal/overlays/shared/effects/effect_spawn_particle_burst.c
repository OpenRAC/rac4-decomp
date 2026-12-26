/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

/* Spawns count particles with a random speed and colour, moving along a direction offset by offset. */

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
} Type2;

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[6];
    union {
        s16 s;
        u8 b;
    } fA;
    u8 padC[0x14];
    Type2 extra_record;
} Type1;

extern f32 rand_range(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern Type1 *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

/* Spawns count particles at a point, each with a random direction spread plus an offset, a
   random speed and a random color strength; a non-zero additive flag changes their blend byte. */
void effect_spawn_particle_burst(vu0_q pos, vu0_q offset, s32 count, s32 end_color, s32 additive, f32 spread, f32 size, f32 arg7)
{
    vu0_q dir;
    Type1 *p;
    Type2 *q;
    s32 color;
    s32 i;
    f32 speed;

    for (i = 0; i < count; i++) {
        speed = size * rand_range(70000.0f, 150000.0f);
        color = color_mix_pal(0, end_color, rand_range(0.2f, 1.0f));
        vector_random_in_shell(&dir, 0.0f, spread);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(dir) : "0"(dir), "j"(offset));
        p = particle_spawn_drifting_smoke(&pos, size * 0.5f, 1.0f, arg7, speed, 0, &dir, end_color, 0);
        if (p != NULL) {
            p->fA.s = 100;
            q = &p->extra_record;
            q->f4 = 2;
            q->fA = color >> 24;
            q->fB = p->fA.b;
            if (additive != 0) {
                p->f3 = 0x44;
            }
        }
    }
}
