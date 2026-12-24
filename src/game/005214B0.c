/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x2E0 - 0xB0];
    f32 f2E0;
    u8 pad2E4[0x370 - 0x2E4];
    s32 f370;
    u8 pad374[0x1C40 - 0x374];
    f32 bob;
    f32 bobVel;
    u8 pad1C48[4];
    f32 z;
    f32 zVel;
    u8 pad1C54[0x1E3C - 0x1C54];
    f32 springVel;
    u8 pad1E40[0x25C4 - 0x1E40];
    f32 scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x25DC - 0x25D0];
    s32 prev;
    u8 pad25E0[0x25E8 - 0x25E0];
    s32 prev2;
} Hero;

extern f32 D_0021DDE8;
extern f32 D_0021DDEC;
extern f32 D_0021DDF4;
extern f32 func_004758E8(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_004757A0(f32 *, f32, f32);

/* value held at or below upper. */
static __inline__ f32 clamp_above(f32 value, f32 upper) {
    value = upper < value ? upper : value;
    return value;
}

static __inline__ void limit_above(f32 *value, f32 upper) {
    *value = clamp_above(*value, upper);
}

/* Updates the height of a hero floating on water, with its bobbing. */
void func_005214B0(Hero *hero) {
    if (hero->f370 > 10 || hero->bob < 0.0f || hero->prev == 0x11 || hero->prev2 == 0x11 || hero->state == 0x99) {
        if (hero->state == 0x35) {
            {
                f32 k = D_0021DDEC;
                f32 sc;
                f32 a = k * 0.03f;
                f32 d = k * 0.3f;
                f32 l = D_0021DDF4 * 1.5f;
                sc = hero->scale;
                func_004758E8(&hero->bob, &hero->springVel, 0.0f, a * sc, d * sc, l * sc);
            }
            hero->bobVel = 0.0f;
        } else {
            {
                f32 a = D_0021DDEC * 0.005f;
                f32 b = D_0021DDE8 * 0.045f;
                f32 sc = hero->scale;
                hero->bobVel -= a * sc * hero->bob + b * sc * hero->bobVel;
            }
            if (fabs_asm(hero->bob) < 0.001f && hero->bobVel < 0.0001f) {
                hero->bobVel = 0.0f;
            }
        }
    }
    hero->bob += hero->bobVel;
    if (hero->state == 0x35 && 0.0f < hero->bob) {
        limit_above(&hero->bobVel, 0.0f);
        {
            f32 t = D_0021DDF4 * 0.7f;
            t *= hero->scale;
            func_004757A0(&hero->bob, 0.0f, t);
        }
    }
    if (hero->state != 0x7E && hero->state != 0x99) {
        {
            f32 k = D_0021DDEC;
            f32 sc;
            f32 a = k * 0.027f;
            f32 d = k * 0.3f;
            sc = hero->scale;
            func_004758E8(&hero->z, &hero->zVel, hero->f2E0, a * sc, d * sc, 0.0f);
        }
    }
    hero->pos = vu0_set_zf(hero->pos, hero->z + -0.12f + hero->bob);
}
