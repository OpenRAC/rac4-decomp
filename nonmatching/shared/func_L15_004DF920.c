/* Not matching yet: SIZE ours 1196 / disc 1176 (tools/try_func.py func_L15_004DF920 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x108];
    void *f108;
    u8 pad10C[0x2B0 - 0x10C];
    vu0_q ends[2];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x69 - 0x20];
    u8 f69;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

typedef struct {
    s32 f0;
    f32 angle;
    f32 rate;
    f32 fC;
    f32 time;
    f32 speed;
    f32 f18;
    f32 scroll;
    f32 f20;
    s32 low;
    s32 high;
    s32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    s32 state;
    vu0_q position;
} Spark;

extern vu0_q *D_00222490;
extern u32 *D_00222494;
extern s32 D_00222140;
extern Spark D_L15_0039AE50[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern s32 func_L15_004D72D8(s32);
extern void func_L15_004D72A0(s32);
extern void func_0046C978(void *, s32, vu0_q *);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern s32 func_00453C68(s32, s32, f32);
extern f32 func_00453B10(f32, f32);
extern void func_L15_004DD658(s32, vu0_q, vu0_q, f32, f32, f32, f32, f32);

/* v turned back by the quaternion q, scaled by the square root of 2; ACC is no operand, so the steps stay without a use. */
static __inline__ vu0_q turn_back(vu0_q v, vu0_q q) {
    vu0_q t;

    __asm__("vopmula.xyz ACC, %0, %1" : : "j"(q), "j"(v));
    __asm__("vmsubaw.xyz ACC, %0, %1w" : : "j"(v), "j"(q));
    __asm__("vopmsub.xyz %0, %1, %2" : "=j"(t) : "j"(v), "j"(q));
    __asm__("vopmula.xyz ACC, %0, %1" : : "j"(q), "j"(t));
    __asm__("vmaddaw.xyz ACC, %0, $vf0w" : : "j"(v));
    __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v) : "j"(t), "j"(q));
    return v;
}

static __inline__ Spark *spark_at(s32 i) {
    return &D_L15_0039AE50[i];
}
static __inline__ void keep2(vu0_q *out, const vu0_q *v) {
    vu0_q saved[1];
    vu0_q r = *v;

    saved[0] = vu0_copy(r);
    *out = saved[0];
}
static __inline__ void keep(vu0_q *out, const vu0_q *v) {
    vu0_q saved[1];

    saved[0] = vu0_copy(*v);
    *out = saved[0];
}

/* v scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    return vu0_resize_copy(v, length);
}

static __inline__ vu0_q scale_q(vu0_q v, vu0_q by) {
    vu0_q r = v;
    __asm__("vmulx.xyzw %0, %0, %1x" : "+j"(r) : "j"(by));
    return r;
}
static __inline__ vu0_q turn_about(vu0_q v, const vu0_q *axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle * 0.5f, vf15);
    vu0_q quat = vu0_sub_y_w(vu0_scale_xyz(*axis, lanes), vu0_clear(), lanes);

    return turn_back(v, vu0_scale(quat, vu0_root2_x()));
}
static __inline__ vu0_q turn_about2(vu0_q v, vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle * 0.5f, vf15);
    vu0_q quat = vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);

    return turn_back(v, vu0_scale(quat, vu0_root2_x()));
}

static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*a, *b);
}
static __inline__ vu0_q cross(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*b, *a, *b);
}

/* FAKEMATCH: the disc saves $s5, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L15_004DF920(Moby *moby) __attribute__((register_precision(s5, 128)));

/* Moves the sparks that fly from a moby's muzzle to its target and draws each as a sprite. */
void func_L15_004DF920(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;

    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, 0x63);
    for (i = 0; i < 0x100; i++) {
        if (func_L15_004D72D8(i)) {
            Spark *spark = &D_L15_0039AE50[i];


            if (spark->state == 1) {
                if (D_00222140 == 0) {
                    vu0_q from, target, way, side, place, turned, away;
                    s32 acc;
                    f32 time = spark->time;
                    f32 size;
                    s32 color;

                    if (time > 1.0f) {
                        time = 1.0f;
                    }
                    if (spark->f2C) {
                        if (moby->f69 == 3) {
                            func_0046C978(vars->f108, 9, &from);
                        } else {
                            func_0046C978(moby, 3, &from);
                        }
                        target = vars->ends[1];
                    } else {
                        if (moby->f69 == 3) {
                            func_0046C978(vars->f108, 8, &from);
                        } else {
                            func_0046C978(moby, 2, &from);
                        }
                        target = vars->ends[0];
                    }
                    away = vu0_sub_xyz(moby->position, from);
                    way = vu0_sub_xyz(target, from);
                    side = vu0_cross_xyz(away, way, away);
                    side = resized(side, (1.0f - time) * 2.0f * (1.0f - spark->f38));
                    vu0_normalize(&way);
                    turn_back(side, vu0_scale(vu0_axis_quat(way, spark->angle * 0.5f), vu0_root2_x()));
                    place = func_004756E0(from, target, time);
                    size = time * 0.3f + 0.3f;
                    if (moby->f69 == 3) {
                        size *= 1.5f;
                    }
                    if (spark->time > 1.0f) {
                        f32 late = spark->time - 1.0f;

                        color = func_00453C68(spark->high, spark->high & 0xFFFFFF, late * late);
                        D_00222494[0] = color;
                    } else {
                        s32 alpha = func_00453C68(spark->low, spark->high, time) >> 24;
                        f32 left = 1.0f - time;

                        if (alpha < 0x40) {
                            alpha = 0x40;
                        }
                        color = (func_00453C68(spark->low, spark->high, 1.0f - left * left) & 0xFFFFFF) | (alpha << 24);
                        D_00222494[0] = color;
                    }
                    D_00222494[1] = color;
                    D_00222494[2] = color;
                    D_00222494[3] = color;
                    func_L15_004DD658(1, place, turned, spark->scroll, spark->f34, size, size, 0.0f);
                    keep(&spark->position, &place);
                    spark->scroll += spark->f20;
                    if (spark->scroll > 1.0f) {
                        spark->scroll -= 1.0f;
                    }
                    spark->angle = func_00453B10(spark->angle, spark->rate);
                    spark->rate += spark->fC;
                    spark->f34 = func_00453B10(spark->f34, spark->f30);
                    spark->time += spark->speed;
                    spark->speed += spark->f18;
                    if (spark->time >= 2.0f) {
                        func_L15_004D72A0(i);
                    }
                } else {
                    func_L15_004D72A0(i);
                }
            }
        }
    }
}
