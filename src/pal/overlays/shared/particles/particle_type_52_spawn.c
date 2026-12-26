#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 pos;
    f32 f10;
    s16 f14;
    s16 f16;
    u8 f18;
    u8 pad19[3];
    s32 f1C;
} Sub;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    u128 f10;
    Sub f20;
} Spark;

extern u8 *D_00276960[];

extern Spark *particle_alloc(s32);
extern s32 color_from_floats(f32, f32, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 random_next_int(void);

Spark *particle_type_52_spawn(u128 *arg0, u128 *arg1, u8 arg2, s32 arg3) {
    Spark *s;
    Sub *sub;
    f32 r;

    s = particle_alloc(0x52);
    if (s != NULL) {
        sub = &s->f20;
        s->f10 = *arg0;
        sub->pos = *arg1;
        s->f4 = color_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        s->f1 = 0;
        s->f9 = 0x44;
        s->f3 = 0x44;
        r = rand_range_pal(0.0f, 1.0f);
        sub->f10 = r;
        s->f8 = (s32)(r * 256.0f);
        s->f2 = D_00276960[0][random_next_int() & 7];
        sub->f18 = arg2;
        sub->f14 = 0;
        sub->f16 = 0;
        if (arg2 < 5) {
            s->fC = rand_range_pal(7000.0f, 10000.0f);
            s->fA = 15 - random_next_int() % 12;
        } else {
            s->fA = 15;
            s->fC = 10000.0f;
        }
        sub->f1C = arg3;
    }
    return s;
}
