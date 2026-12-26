/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Type2 {
    u8 pad0[0x1C4];
    f32 base_height;
    u8 pad1C8[0x59C];
    f32 f764;
    u8 pad768[0x4];
    u8 f76C[0x10];
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24];
    f32 f44;
    u8 pad48[0x22];
    u16 f6A;
    u8 pad6C[0x40];
    Type2 *pvars;
} Type1;

extern f32 lerp_float(f32 first, f32 last, f32 fraction);
extern void moby_ground_lightning_update(void *, void *, void *, void *, s32, s32, s32, s32);
extern s32 D_00222B20;
extern char squad_bot_rise_lightning_settings[];

/* Holds a value between two bounds. */
static inline f32 clamp(f32 value, f32 lower, f32 upper)
{
    value = value > upper ? upper : value;
    return value < lower ? lower : value;
}

/* `count` over `total`, held between 0 and 1. */
static inline f32 fraction(f32 count, f32 total)
{
    return clamp(count / total, 0.0f, 1.0f);
}

/* Raises the moby over 300 frames: its height goes one unit up from the stored base while f44
   eases from a stored value to 0, and an effect is drawn. Returns 1 once the time is up. */
s32 squad_bot_update_rise(Type1 *moby)
{
    Type2 *vars = moby->pvars;
    vu0_q v;
    vu0_q zv;
    f32 t;
    f32 z;

    t = fraction(moby->f6A, 300.0f);
    z = vars->base_height + t;
    v = moby->position;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(v), "=&j"(zv)
            : "r"((s64)*(s32 *)&z));
    moby->position = v;
    moby->f44 = lerp_float(vars->f764, 0.0f, t);
    moby_ground_lightning_update(&D_00222B20, moby, vars->f76C, squad_bot_rise_lightning_settings, 10, 20, 0x60608080, 1);
    return t >= 1.0f;
}
