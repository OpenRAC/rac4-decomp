#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    u8 pad44[4];
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 pad54[0x1C];
    s16 f70;
    u8 pad72[2];
    s32 f74;
    u8 pad78[8];
} ExhaustTrail;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Type2;

extern ExhaustTrail shot_trail_effect_defaults;
extern f32 rand_range(f32 a0, f32 a1);
extern void *shatter_explosion_spawn_simple(ExhaustTrail *arg0, s32 arg1);

/* Copies the template `shot_trail_effect_defaults`, sets its fields from the object position, arg2 and `rand_range`(0.4f, 1.0f), and passes it to `shatter_explosion_spawn_simple`. */
void *homing_rocket_spawn_exhaust(Type2 *obj, s32 arg1, vu0_q arg2)
{
    ExhaustTrail fx;

    fx = shot_trail_effect_defaults;
    fx.f38 = rand_range(0.4f, 1.0f);
    fx.f34 = 1.0f;
    fx.f20 = arg2;
    fx.f30 = 6.0f;
    fx.f42 = 0x23;
    fx.f40 = 0x2D;
    fx.f4C = 0.45f;
    fx.f4A = 0xF;
    fx.f48 = 0x28;
    fx.f74 = 0;
    fx.f3E = fx.f70 = 2;
    fx.f3C = 4;
    fx.f50 = 2.0f;
    fx.f0 = obj->f10;
    return shatter_explosion_spawn_simple(&fx, 2);
}
