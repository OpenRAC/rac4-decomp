/* Not matching yet: SIZE ours 428 / disc 436 (tools/try_func.py func_00428448 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x2EF0];
    u8 *moby;
} Hero;

typedef struct {
    u8 pad0[0x1C];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern vu0_q D_00224D40[];
f32 D_0021E800 = 0.0f;
f32 D_0021E804 = 0.0f;
extern s32 func_00472590(s32, s32);
extern u8 *func_004932F0(vu0_q *, s32, u32, s32, s32, u128, s32, f32, f32, f32);
extern void func_004EA1C8(u8 *, vu0_q *, s32);

static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(r));
    }
    return out;
}

/* Draws the two glows of every point and moves the points against the hero's up direction. */
void func_00428448(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q *pos = D_00224D40;
    s32 i;
    u32 colorA = 0x7F2020;
    u32 colorB = 0xFF4040;

    for (i = 24; i >= 0; i--) {
        vu0_q dir;
        u128 ring = 0;
        s32 r = func_00472590(0, 0x6F) << 24;
        u8 *p;

        p = func_004932F0(pos, 0xC, colorA | r, 0, 1, ring, 0, D_0021E800 * 0.5f, D_0021E800, 0.0f);
        if (p) {
            p[9] = 0x74;
        }
        p = func_004932F0(pos, 0xC, colorB | r, 1, 1, ring, 0, D_0021E804 * 0.5f, D_0021E804, 0.0f);
        if (p) {
            p[9] = 0x74;
        }
        func_004EA1C8(vars->hero->moby + 0x10, &dir, 0);
        dir = resize(dir, -0.0027777778f);
        *pos = vu0_add_xyz(*pos, dir);
        pos++;
    }
}
