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
extern struct {
    vu0_q *points;
    s32 *colors;
} D_00222490;

s32 D_00222140 = 0;
f32 D_00222144 = 0;
extern vu0_q D_0039A930[2];
extern vu0_q D_0039A950[2];
extern Puff D_0039AE50[256];

static __inline__ void put(vu0_q *out, vu0_q v) {
    vu0_q slot[1];

    slot[0] = vu0_copy(v);
    *out = slot[0];
}

static __inline__ void set_vec(vu0_q *to, vu0_q v) {
    *to = v;
}

static __inline__ vu0_q get_vec(const vu0_q *v) {
    return *v;
}

/* A vector resized to a length, read through its address. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    return vu0_resize_copy(get_vec(&v), length);
}

static __inline__ void add_to(vu0_q *to, vu0_q step) {
    *to = vu0_add_xyz(*to, step);
}

static __inline__ void set_colors(s32 color) {
    D_00222490.colors[0] = color;
    D_00222490.colors[1] = color;
    D_00222490.colors[2] = color;
    D_00222490.colors[3] = color;
}

/* v turned around an axis. */
static __inline__ vu0_q spun(vu0_q v, vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    vu0_q quat = vu0_axis_xyz(axis, lanes);

    quat = vu0_sub_y_w(quat, vu0_clear_here(), lanes);
    return vu0_spin_back(v, vu0_scale_root2(quat));
}

/* FAKEMATCH: the disc saves $fp, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L15_004DEF50(Moby *moby) __attribute__((register_precision(fp, 128)));

/* Draws the puffs that run along a beam between two joints of the moby, and moves each of them on.
 * tail is never set, as on the disc: func_L15_004DD658 gets it from a register that nothing has written. */
void func_L15_004DEF50(Moby *moby) {
    vu0_q from, to, axis;
    vu0_q along;
    vu0_q up, way, toward, side, center, point, place, tail;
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
                    way = side;
                    /* FAKEMATCH: leaves no code. The disc keeps the cross product and its copy in two registers, one for each arm; without a
                     * second set of side, gcse's copy propagation reads side in both arms and drops the copy. */
                    side = get_vec(&side);
                    if (moby->f69 == 1) {
                        up = vu0_resize_own_line(way, (1.0f - t) * 2.0f * (1.0f - puff->f38));
                    } else {
                        up = resized(side, (1.0f - t) * 4.0f * (1.0f - puff->f38));
                    }
                    set_vec(&axis, along);
                    vu0_normalize(&axis);
                    up = spun(up, axis, puff->f04);
                    place = func_004756E0(from, to, puff->f00);
                    center = place;
                    add_to(&place, up);
                    point = place;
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
