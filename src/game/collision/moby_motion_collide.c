/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
} Object;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    f32 f10;
    u8 pad14[8];
    s32 f1C;
    u8 pad20[0x12];
    u8 f32;
    u8 pad33[3];
    u16 f36;
    u8 pad38[0x4C - 0x38];
    Object *f4C;
    Object *f50;
    u8 pad54[8];
    Object *f5C;
    u8 pad60[0x78 - 0x60];
    f32 f78;
    u8 pad7C[0xBC - 0x7C];
    f32 fBC;
    u8 padC0[0xC];
    f32 fCC;
    u8 padD0[0xF8 - 0xD0];
    f32 fF8;
    s32 fFC;
    u8 pad100[0x20];
    vu0_q f120;
    u8 pad130[0x40];
    vu0_q f170;
    vu0_q f180;
} Body;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    s32 f1C;
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
} Hit;

typedef struct {
    u8 pad0[0x2C];
    f32 f2C;
} State;

extern Hit D_00239740;
extern s32 func_004420A0(vu0_q *, f32, s32, Object *);
extern s32 func_00445488(void);
extern State *func_00476660(Object *);
extern void func_0047EB50(void);
extern void func_0047EB58(void);

static __inline__ f32 length(vu0_q v, s32 *acc) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), *acc), saved);
    return vu0_read_x(root);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ f32 dot(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q saved[1];
    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
    return vu0_read_x(saved[0]);
}

static __inline__ vu0_q *hit_point(void) {
    return &D_00239740.f20;
}

static __inline__ vu0_q *hit_place(void) {
    return &D_00239740.f30;
}

static __inline__ vu0_q *hit_normal(void) {
    return &D_00239740.f40;
}

static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = x > high ? high : x;
    return x < low ? low : x;
}

/* A collision mask with a kind of surface in its second byte. */
static __inline__ s32 pick(s32 mask, s32 kind) {
    return mask | (kind << 8);
}

/* Keeps the last hit and how deep a ball around the point lies in its surface: 1 at its centre, 0 at its edge. */
static __inline__ void set_depth(Body *b, vu0_q *at) {
    vu0_q saved[3];
    vu0_q sum, root;
    f32 depth;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(vu0_sub_xyz(*at, *hit_point()), *hit_normal()), vu0_ones(), acc);
    saved[0] = sum;
    depth = vu0_read_x(sum);
    sum = vu0_sum_acc(vu0_mul(*hit_normal(), *hit_normal()), vu0_ones(), acc);
    root = vu0_sqrt(sum, saved + 1);
    b->fF8 = 1.0f - depth / vu0_read_x(root) / b->f78;
    b->f180 = *hit_normal();
    b->f170 = *hit_point();
    b->fF8 = clamp(b->fF8, 0.0f, 1.0f);
}

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Moves a vector by another. */
static __inline__ void add_to(vu0_q *v, vu0_q by) {
    *v = vu0_add_xyz(*v, by);
}

/* Takes a vector from another. */
static __inline__ void take_from(vu0_q *v, vu0_q by) {
    *v = vu0_sub_xyz(*v, by);
}

/* The z of a vector in memory. */
static __inline__ f32 z_of(const vu0_q *v) {
    return vec_z(*v);
}

/* A vector in memory scaled to a length. */
static __inline__ vu0_q resized_at(const vu0_q *v, f32 length) {
    return vu0_resize_copy(vu0_from_quad(*v), length);
}

/* Moves a body by its velocity against what stands around it: slides along it, or is pushed out of it. Returns 1 if it was pushed. */
s32 moby_motion_collide(Object *moby, Body *motion, s32 slide) {
    vu0_q at;
    s32 mask;
    s32 result;
    s32 pushed;
    s32 i;

    motion->f50 = 0;
    if (motion->f0 & 4) {
        func_0047EB58();
    }
    if (motion->f5C != 0) {
        motion->f5C->f98 = 0;
    }
    if (motion->f4C != 0) {
        if (motion->f4C->f20 == 0xFE) {
            motion->f4C = 0;
        } else if (motion->f4C->f20 == 0xFD) {
            motion->f4C = 0;
        } else {
            motion->f4C->f98 = 0;
        }
    }
    mask = 4;
    if (motion->f32 >= 3) {
        if (motion->f0 & 0x4000) {
            mask |= 0x10;
        }
    } else if (motion->f0 & 0x2000) {
        mask |= 0x10;
    }
    if (motion->f0 & 1) {
        mask |= 2;
    }
    result = 0;
    for (i = 0; i < 4; i++) {
        s32 kind;

        pushed = 0;
        at = vu0_add_xyz(motion->f120, moby->f10);
        at = vu0_add_z(at, vu0_float_x(motion->f78 + motion->f10));
        motion->f36++;
        if (!func_004420A0(&at, motion->f78, mask, moby)) {
            break;
        }
        kind = func_00445488();
        if ((motion->f0 & 0x1000) && !(mask & 0x20) && kind >= 0 && ((motion->f1C >> kind) & 1)) {
            motion->fFC = kind;
            set_depth(motion, &at);
            mask = pick(mask | 0x20, kind);
        } else if (slide) {
            vu0_q way = *hit_normal();
            vu0_q line, velocity, unit;
            f32 speed, reach;
            s32 acc;

            vu0_normalize(&way);
            line = way;
            velocity = motion->f120;
            speed = dot(velocity, line, &acc);
            unit = line;
            reach = speed;
            if (reach < 0.0f) {
                if (z_of(&line) >= 0.707f) {
                    motion->fCC = vec_z(velocity) * 1.5f;
                    take_from(&motion->f120, resized(line, reach));
                } else {
                    reach = speed * -(func_00476660(moby)->f2C + 1.0f);
                    add_to(&motion->f120, resized_at(&unit, reach));
                }
            }
        } else {
            motion->fF8 = 0.0f;
            motion->fFC = -1;
            motion->f50 = D_00239740.f18;
            if (D_00239740.f18 != 0 && D_00239740.f1C < 0) {
                *hit_place() = vu0_min_z(*hit_place(), vu0_float_x(vu0_lane_z(at)));
            }
            motion->f120 = vu0_add_apart_xyz(motion->f120, vu0_sub_xyz(*hit_place(), at));
            pushed = 1;
        }
        result |= pushed;
    }
    if (result) {
        f32 speed = length_xy(motion->f120);

        if (speed > motion->fBC) {
            motion->f120 = vu0_scale_xyz(motion->f120, vu0_float_x(motion->fBC / speed));
        } else {
            motion->fBC = speed;
        }
    }
    if (motion->f4C != 0) {
        motion->f4C->f98 = motion->f4C->f24->f10;
    }
    if (motion->f5C != 0 && moby->f98 != 0) {
        motion->f5C->f98 = motion->f5C->f24->f10;
    }
    if (motion->f0 & 4) {
        func_0047EB50();
    }
    return result;
}
