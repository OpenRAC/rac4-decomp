/* cflags: @divpad -mvu0-use-vf0-vf7 */
/* PAL near miss. MATCH, only with a changed local copy of a vu0.h helper.
 * Check: python3 tools/check_func.py --version pal func_L15_004E15C8 nonmatching/pal/l15_control_level/func_L15_004E15C8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x108];
    void *body;
    u8 pad10C[0x2B0 - 0x10C];
    vu0_q left;
    vu0_q right;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 kind;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

typedef struct {
    f32 pad0;
    f32 angle;
    f32 speed;
    f32 gain;
    f32 size;
    f32 growth;
    f32 growth_gain;
    f32 phase;
    f32 phase_step;
    s32 from;
    s32 to;
    s32 side;
    f32 turn_step;
    f32 turn;
    f32 part;
    s32 state;
    vu0_q position;
} Spark;

s32 D_002221F0 = 0;

typedef struct {
    vu0_q *points;
    s32 *colors;
} Sheet;

extern Sheet D_00222590;
extern Spark D_0039AE50[];

extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern f32 func_00454328(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_0046D258(void *, s32, vu0_q *);
/* FAKEMATCH: const. The function only computes, but the original did not say so: src/overlays/l15_control_level/L15_004E0030.c calls it without
 * using the result, and GCC would drop those calls. Without it the load of the angle has one dependent more in the first scheduling pass
 * (the call may write it) and goes in front of the 0.5: 4 words. */
extern vu0_q func_00475FC0(vu0_q, vu0_q, f32) __attribute__((const));
extern void func_L15_004D8F20(s32);
extern s32 func_L15_004D8F58(s32);
extern void func_L15_004DF300(s32, vu0_q, vu0_q, f32, f32, f32, f32, f32);

/* vu0_resize_copy with the ones of vu0_sum_late_ones. */
static __inline__ vu0_q resize_copy(f32 length, vu0_q v) {
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, q;

    vu0_resize_copy_begin(v, length, vu0_sum_late_ones(vu0_mul(r, r)), r, sum, q);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* A vector at a length of 1. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    return resize_copy(length, v);
}

/* The quaternion of a turn about a unit axis; half is half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes, clear, quat;

    lanes = vu0_c60_apart(half, vf15);
    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(clear));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
    __asm__("vsuby.w %0, %1, %2y" : "+j"(quat) : "j"(clear), "j"(lanes));
    return quat;
}

/* Stores a vector at a length of 1. */
static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize_sum(to, vu0_sum_late_ones(vu0_mul(v, v)));
}

/* v turned about a unit axis. FAKEMATCH: no instruction writes out. The disc has no last step and nothing reads the result; the output in
 * memory keeps the step before it, as in vu0_turn_dead of include/vu0.h. */
static __inline__ vu0_q turned(vu0_q v, vu0_q axis, const f32 *angle) {
    static s32 out;
    f32 half = 0.5f;
    vu0_q q = vu0_scale_root2(axis_quat(axis, half * *angle));
    vu0_q t;
    s32 acc;

    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(t), "+l"(acc) : "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %2, $vf0w" : "=m"(out) : "l"(acc), "j"(v));
    return v;
}

/* Sets the colours of the four corners. */
static __inline__ void paint(s32 color) {
    D_00222590.colors[0] = color;
    D_00222590.colors[1] = color;
    D_00222590.colors[2] = color;
    D_00222590.colors[3] = color;
}

/* Stores a vector. */
static __inline__ void put(vu0_q *to, vu0_q v) {
    vu0_q saved[1];

    *to = saved[0] = vu0_copy(v);
}

/* FAKEMATCH: the disc saves $s5, which holds the word of the root of 2, with sq, and GCC saves with sq only a register that an insn sets in a
 * 128-bit mode. */
void func_L15_004E15C8(Moby *moby) __attribute__((register_precision(s5, 128)));

void func_L15_004E15C8(Moby *moby) {
    Vars *vars;
    vu0_q none;
    s32 i;

    func_0044D960(&D_00222590, 1, 1, 1);
    func_0044DBE0(&D_00222590, 0x63);
    vars = moby->vars;
    for (i = 0; i < 256; i++) {
        if (func_L15_004D8F58(i)) {
            Spark *spark = &D_0039AE50[i];

            if (spark->state == 1) {
                if (D_002221F0 == 0) {
                    vu0_q point, unit, line, end, side, arm;
                    vu0_q at;
                    f32 part = spark->size;
                    f32 width;

                    if (part > 1.0f) {
                        part = 1.0f;
                    }
                    if (spark->side != 0) {
                        if (moby->kind == 3) {
                            func_0046D258(vars->body, 9, &point);
                        } else {
                            func_0046D258(moby, 3, &point);
                        }
                        end = vars->right;
                    } else {
                        if (moby->kind == 3) {
                            func_0046D258(vars->body, 8, &point);
                        } else {
                            func_0046D258(moby, 2, &point);
                        }
                        end = vars->left;
                    }
                    line = vu0_sub_xyz(end, point);
                    arm = vu0_sub_xyz(moby->position, point);
                    side = vu0_copy(resize(vu0_cross_xyz(arm, line, arm), (1.0f - part) * 2.0f * (1.0f - spark->part)));
                    unit_at(&unit, line);
                    side = turned(side, unit, &spark->angle);
                    at = func_00475FC0(point, end, part);
                    width = part * 0.3f + 0.3f;
                    if (moby->kind == 3) {
                        width *= 1.5f;
                    }
                    if (spark->size > 1.0f) {
                        part = spark->size - 1.0f;
                        paint(func_00454480(spark->to, spark->to - (spark->to & 0xFF000000), part * part));
                    } else {
                        s32 alpha = func_00454480(spark->from, spark->to, part) >> 24;
                        f32 rest = 1.0f - part;

                        if (alpha < 0x40) {
                            alpha = 0x40;
                        }
                        alpha <<= 24;
                        paint((func_00454480(spark->from, spark->to, 1.0f - rest * rest) & 0xFFFFFF) | alpha);
                    }
                    func_L15_004DF300(1, at, none, spark->phase, spark->turn, width, width, 0.0f);
                    put(&spark->position, at);
                    spark->phase += spark->phase_step;
                    if (spark->phase > 1.0f) {
                        spark->phase -= 1.0f;
                    }
                    spark->angle = func_00454328(spark->angle, spark->speed);
                    spark->speed += spark->gain;
                    spark->turn = func_00454328(spark->turn, spark->turn_step);
                    spark->size += spark->growth;
                    spark->growth += spark->growth_gain;
                    if (spark->size >= 2.0f) {
                        func_L15_004D8F20(i);
                    }
                } else {
                    func_L15_004D8F20(i);
                }
            }
        }
    }
}
