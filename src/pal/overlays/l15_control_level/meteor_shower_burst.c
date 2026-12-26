/* cflags: -G16 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
typedef int PalEffectQuad __attribute__((mode(TI)));

s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

typedef struct {
    PalEffectQuad position;
    PalEffectQuad f10;
    PalEffectQuad direction;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 pad54[0x1C];
    s16 f70;
    u8 pad72[2];
    f32 f74;
    u8 pad78[8];
} TrailEffect;

extern PalEffectQuad zero_vector;
extern TrailEffect shot_trail_effect_defaults;
extern f32 rand_range_pal(f32, f32);
extern void shatter_explosion_spawn_simple(TrailEffect *, s32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_00414308(TrailEffect *, vu0_q *, s32, s32, s32, s32);

/* Starts fifteen trails at the position, adds three to seven slower ones with random speed
   factors, then emits a coloured burst there. */
void meteor_shower_burst(vu0_q position) {
    TrailEffect fx;
    vu0_q speed;
    u8 *part;
    s32 n;
    s32 i;
    s32 kind;

    fx = shot_trail_effect_defaults;
    fx.f38 = rand_range_pal(2.4f, 6.0f);
    fx.f34 = 4.0f;
    fx.f74 = 8.0f;
    {
        vu0_q lo = vu0_pair_const_q(0, 0);
        vu0_q hi = vu0_pair_const_q(0x3F800000, 0);
        fx.direction = vu0_join(lo, hi);
    }
    fx.f30 = 2.0f;
    fx.f42 = 200;
    fx.f40 = 300;
    fx.f70 = 2;
    fx.f4C = 0.45f;
    fx.f4A = 15;
    fx.f48 = 40;
    fx.f3E = 20;
    fx.f3C = 30;
    fx.f50 = 14.0f;
    fx.position = position;
    shatter_explosion_spawn_simple(&fx, 15);
    n = rand_int_pal(3, 7);
    for (i = 0; i < n; i++) {
        speed = fx.direction;
        speed = vu0_scale_xyz(speed, vu0_const_x(0x3DCCCCCE));
        kind = rand_below_pal(3) == 0 ? 2 : 0;
        part = func_00414308(&fx, &speed, rand_int_pal(167, 208), kind, 0, 1);
        if (part != 0) {
            *(f32 *)(part + 0x70) *= rand_range_pal(0.900000036f, 1.5f);
        }
    }
    explosion_spawn(position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.0f, 0.0f, 0.0f, 2.0f,
                  0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, zero_vector);
}
