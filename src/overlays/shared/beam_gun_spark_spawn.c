/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    f32 speed;
    f32 spin;
    f32 scale;
    s32 pad1C;
    s32 life;
    s32 life_max;
    f32 fade;
    u8 pad2C[0x10];
    s32 state;
} Spark;

extern Spark *spark_pool_alloc(void);
extern f32 rand_range(f32 low, f32 high);
extern s32 rand_int(s32 low, s32 high);

// Spawns a spark at pos with random speed, spin, scale, life and fade.
void beam_gun_spark_spawn(vu0_q pos)
{
    Spark *s = spark_pool_alloc();
    union { vu0_q q; f32 x; } saved;
    s32 life;

    if (s != NULL) {
        /* copy of pos */
        saved.q = vu0_copy(pos);
        s->position = saved.q;
        s->speed = rand_range(0.00833333377f, 0.0166666675f);
        s->spin = rand_range(0.000138888892f, 0.000277777785f);
        s->scale = rand_range(0.25f, 0.75f);
        s->pad1C = 0;
        life = rand_int(20, 60);
        s->life = life;
        s->life_max = life;
        s->fade = rand_range(0.175f, 0.25f);
        s->state = 2;
    }
}
