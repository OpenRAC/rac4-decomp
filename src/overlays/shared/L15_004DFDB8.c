/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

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

extern Spark *func_L15_004D71F0(void);
extern f32 func_004725D8(f32 low, f32 high);
extern s32 func_00472590(s32 low, s32 high);

// Spawns a spark at pos with random speed, spin, scale, life and fade.
void func_L15_004DFDB8(vu0_q pos)
{
    Spark *s = func_L15_004D71F0();
    union { vu0_q q; f32 x; } saved;
    s32 life;

    if (s != NULL) {
        /* copy of pos */
        saved.q = vu0_copy(pos);
        s->position = saved.q;
        s->speed = func_004725D8(0.00833333377f, 0.0166666675f);
        s->spin = func_004725D8(0.000138888892f, 0.000277777785f);
        s->scale = func_004725D8(0.25f, 0.75f);
        s->pad1C = 0;
        life = func_00472590(20, 60);
        s->life = life;
        s->life_max = life;
        s->fade = func_004725D8(0.175f, 0.25f);
        s->state = 2;
    }
}
