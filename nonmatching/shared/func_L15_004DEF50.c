/* Not matching yet: SIZE ours 1600 / disc 1624 (tools/try_func.py func_L15_004DEF50 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

struct Moby;

typedef struct {
    u8 pad00[0x108];
    struct Moby *f108;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 f69;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    s32 f3C;
    vu0_q f40;
} Puff;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern s32 func_L15_004D72D8(s32);
extern void func_L15_004D72A0(s32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_00453B10(f32, f32);
extern void func_L15_004DD658(s32, vu0_q, vu0_q, f32, f32, f32, f32, f32);
extern vu0_q *D_00222490;
extern struct {
    s32 *colors;
    void *texcoords;
} D_00222494;
extern s32 D_00222140;
extern f32 D_00222144;
extern vu0_q D_0039A930[2];
extern vu0_q D_0039A950[2];
extern Puff D_0039AE50[256];

static __inline__ vu0_q RIN(vu0_q v, f32 length) {
    vu0_q r = vu0_resize_copy(v, length);
    return r;
}
#define OWN(v, l) vu0_resize_copy_own(l, v)
static __inline__ vu0_q RV(vu0_q v, f32 length) {
 vu0_q w = v; w = vu0_resize_copy(w, length); return w;
}
static __inline__ vu0_q RCI(vu0_q v, f32 length) {
    vu0_q saved[2];
    return vu0_resize_in(v, length, saved);
}

static __inline__ void put(vu0_q *out, vu0_q v) {
    vu0_q slot[1];

    slot[0] = vu0_copy(v);
    *out = slot[0];
}

#define axis_quat(axis, half) \
    __extension__({ s32 vf15_; vu0_q lanes_ = vu0_c60_apart(half, vf15_), q_, z_; \
        __asm__("vmulx.xyz %0, %1, %2x" : "=j"(q_) : "j"(axis), "j"(lanes_)); \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(z_)); \
        __asm__("vsuby.w %0, %1, %2y" : "+j"(q_) : "j"(z_), "j"(lanes_)); q_; })
#define axis_quat2(axis, half) \
    __extension__({ s32 vf15_; vu0_q z_, lanes_ = vu0_c60_apart(half, vf15_), q_; \
        __asm__("vmulx.xyz %0, %1, %2x" : "=j"(q_) : "j"(axis), "j"(lanes_)); \
        z_ = vu0_clear(); \
        __asm__("vsuby.w %0, %1, %2y" : "+j"(q_) : "j"(z_), "j"(lanes_)); q_; })
/* A quaternion times the square root of 2. */
#define scale_root2(v)                                                  \
    __extension__({                                                     \
        vu0_q v_ = (v), x_; s32 word_;                                      \
        __asm__("lui %0, 0x3FB5" : "=r"(word_));                        \
        __asm__("ori %0, %0, 0x4F3" : "+r"(word_));                     \
        __asm__("qmtc2.ni %1, %0" : "=j"(x_) : "r"(word_));             \
        __asm__("vmulx.xyzw %0, %0, %1x" : "+j"(v_) : "j"(x_));         \
        v_;                                                             \
    })

static __inline__ void add_to(vu0_q *to, vu0_q step) {
    *to = vu0_add_xyz(*to, step);
}

static __inline__ void set_colors(s32 color) {
    D_00222494.colors[0] = color;
    D_00222494.colors[1] = color;
    D_00222494.colors[2] = color;
    D_00222494.colors[3] = color;
}

static __inline__ vu0_q spun(vu0_q v, vu0_q axis, f32 angle) {
    vu0_q quat = axis_quat(axis, angle * 0.5f);

    quat = scale_root2(quat);
    return vu0_spin_back(v, quat);
}

/* FAKEMATCH: the disc saves $fp, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L15_004DEF50(Moby *moby) __attribute__((register_precision(fp, 128)));

/* Draws the puffs that run along a beam between two joints of the moby, and moves each of them on. */
void func_L15_004DEF50(Moby *moby) {
    vu0_q from, to, axis;
    vu0_q along;
    vu0_q up, toward, side, center, point, middle, place, tail;
    Vars *vars;
    Puff *puff;
    s32 i;
    f32 t, size, gone;
    s32 high;

    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, 0x63);
    vars = moby->vars;
    for (i = 0; i < 256; i++) {
        if (func_L15_004D72D8(i)) {
            puff = &D_0039AE50[i];
            if (puff->f3C == 0) {
                if (D_00222140 == 0) {
                    t = puff->f10;
                    if (t > 1.0f) t = 1.0f;
                    if (puff->f2C == 3) {
                        func_0046C978(vars->f108, 9, &from);
                        func_0046C978(vars->f108, 9, &to);
                    } else if (puff->f2C == 2) {
                        func_0046C978(vars->f108, 8, &from);
                        func_0046C978(vars->f108, 8, &to);
                    } else if (puff->f2C == 1) {
                        if (moby->f69 == 3) {
                            from = D_0039A950[0];
                            to = D_0039A950[1];
                        } else {
                            func_0046C978(moby, 1, &from);
                            func_0046C978(moby, 3, &to);
                        }
                    } else {
                        if (moby->f69 == 3) {
                            from = D_0039A930[0];
                            to = D_0039A930[1];
                        } else {
                            func_0046C978(moby, 0, &from);
                            func_0046C978(moby, 2, &to);
                        }
                    }
                    toward = vu0_sub_xyz(moby->position, from);
                    along = vu0_sub_xyz(to, from);
                    side = vu0_cross_xyz(toward, along, toward);
                    if (moby->f69 == 1) {
                        up = vu0_resize_copy(side, (1.0f - t) * 2.0f * (1.0f - puff->f38));
                    } else {
                        up = vu0_resize_copy(side, (1.0f - t) * 4.0f * (1.0f - puff->f38));
                    }
                    axis = along;
                    vu0_normalize(&axis);
                    up = spun(up, axis, puff->f04);
                    center = func_004756E0(from, to, puff->f00);
                    point = center;
                    add_to(&point, up);
                    if (moby->f69 == 1) {
                        size = t * 0.65f + puff->f38 * 0.5f + 0.3f;
                    } else {
                        size = (t * 0.65f + puff->f38 * 0.5f + 0.3f) * 1.15f;
                    }
                    if (puff->f10 > 1.0f) {
                        t = puff->f10 - 1.0f;
                        set_colors(func_00453C68(puff->f28, puff->f28 & 0xFFFFFF, t * t));
                    } else {
                        high = func_00453C68(puff->f24, puff->f28, t) & 0xFF000000;
                        gone = 1.0f - t;
                        set_colors((func_00453C68(puff->f24, puff->f28, 1.0f - gone * gone) & 0xFFFFFF) | high);
                    }
                    if (moby->f69 == 1) {
                        place = func_004756E0(point, to, D_00222144 * D_00222144);
                    } else {
                        place = func_004756E0(point, center, D_00222144 * D_00222144);
                    }
                    if (moby->f69 == 3) {
                        func_L15_004DD658(1, place, tail, puff->f1C, puff->f34, size, size, 0.25f);
                    } else {
                        func_L15_004DD658(1, place, tail, puff->f1C, puff->f34, size, size, 0.0f);
                    }
                    put(&puff->f40, place);
                    puff->f1C += puff->f20;
                    if (puff->f1C > 1.0f) puff->f1C -= 1.0f;
                    puff->f04 = func_00453B10(puff->f04, puff->f08);
                    puff->f08 += puff->f0C;
                    puff->f34 = func_00453B10(puff->f34, puff->f30);
                    puff->f10 += puff->f14;
                    puff->f14 += puff->f18;
                    if (puff->f10 >= 2.0f) func_L15_004D72A0(i);
                } else {
                    func_L15_004D72A0(i);
                }
            }
        }
    }
}
