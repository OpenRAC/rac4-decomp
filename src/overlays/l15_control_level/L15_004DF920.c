/* cflags: @divpad -fno-rerun-loop-opt -mvu0-use-vf0-vf7 */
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

typedef struct {
    vu0_q *corners;
    s32 *colors;
} Sprite;

extern Sprite D_00222490;
s32 D_00222140 = 0;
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

/* Stores the place in the spark through a copy of its own. */
static __inline__ void put(vu0_q *out, vu0_q v) {
    vu0_q slot[1];

    slot[0] = vu0_copy(v);
    *out = slot[0];
}

static __inline__ void set_vec(vu0_q *to, vu0_q v) {
    *to = v;
}

/* The place a part of the way between two points. The offset beside the way is turned around it by an angle, but nobody adds it. */
static __inline__ vu0_q place_at(vu0_q from, vu0_q to, const f32 *at, vu0_q offset, vu0_q axis, const f32 *angle) {
    f32 part = *at;
    f32 half = 0.5f;
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(*angle * half, vf15);
    vu0_q quat = vu0_axis_xyz(axis, lanes);

    quat = vu0_sub_y_w(quat, vu0_clear_here(), lanes);
    vu0_spin_back_dead(offset, vu0_scale_root2(quat));
    return func_004756E0(from, to, part);
}

static __inline__ void set_colors(s32 color) {
    D_00222490.colors[0] = color;
    D_00222490.colors[1] = color;
    D_00222490.colors[2] = color;
    D_00222490.colors[3] = color;
}

/* FAKEMATCH: the disc saves $s5, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L15_004DF920(Moby *moby) __attribute__((register_precision(s5, 128)));

/* Moves the sparks that fly from a moby's muzzle to its target and draws each as a sprite.
 * tail is never set, as on the disc: func_L15_004DD658 gets it from a register ($s7) that nothing has written. */
void func_L15_004DF920(Moby *moby) {
    Vars *vars;
    s32 i;

    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, 0x63);
    vars = moby->vars;
    for (i = 0; i < 0x100; i++) {
        if (func_L15_004D72D8(i)) {
            Spark *spark = &D_L15_0039AE50[i];

            if (spark->state == 1) {
                if (D_00222140 == 0) {
                    vu0_q from, target, away, way, side, offset, axis, ones, place, tail;
                    f32 time = spark->time;
                    f32 size;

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
                    offset = vu0_copy(vu0_resize_copy_ones(side, (1.0f - time) * 2.0f * (1.0f - spark->f38), &ones));
                    set_vec(&axis, way);
                    vu0_normalize_sum(&axis, vu0_sum_lo_xyz(vu0_mul(axis, axis), ones));
                    place = place_at(from, target, &time, offset, axis, &spark->angle);
                    size = time * 0.3f + 0.3f;
                    if (moby->f69 == 3) {
                        size *= 1.5f;
                    }
                    if (spark->time > 1.0f) {
                        time = spark->time - 1.0f;
                        set_colors(func_00453C68(spark->high, spark->high & 0xFFFFFF, time * time));
                    } else {
                        s32 alpha = func_00453C68(spark->low, spark->high, time) >> 24;
                        f32 left = 1.0f - time;

                        if (alpha < 0x40) {
                            alpha = 0x40;
                        }
                        alpha <<= 24;
                        set_colors((func_00453C68(spark->low, spark->high, 1.0f - left * left) & 0xFFFFFF) | alpha);
                    }
                    func_L15_004DD658(1, place, tail, spark->scroll, spark->f34, size, size, 0.0f);
                    put(&spark->position, place);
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
