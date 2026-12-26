/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *moby_class;
    u8 pad28[0x98 - 0x28];
    s32 collision;
} Moby;

typedef struct {
    s32 flags;
    u8 pad4[0xC];
    f32 f10;
    u8 pad14[8];
    s32 f1C;
    u8 pad20[0x12];
    u8 f32;
    u8 pad33[3];
    u16 f36;
    u8 pad38[0x4C - 0x38];
    Moby *f4C;
    Moby *hit_moby;
    u8 pad54[8];
    Moby *f5C;
    u8 pad60[0x78 - 0x60];
    f32 radius;
    u8 pad7C[0xBC - 0x7C];
    f32 fBC;
    u8 padC0[0xC];
    f32 fCC;
    u8 padD0[0xF8 - 0xD0];
    f32 fF8;
    s32 fFC;
    u8 pad100[0x20];
    vu0_q velocity;
    u8 pad130[0x40];
    vu0_q hit_point;
    vu0_q hit_normal;
} MobyMotion;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    s32 f1C;
    vu0_q point;
    vu0_q f30;
    vu0_q normal;
} CollisionHit;

typedef struct {
    u8 pad0[0x2C];
    f32 f2C;
} MobyReactionVars;

extern CollisionHit coll_hit;
extern s32 coll_sphere_push(vu0_q *, f32, s32, Moby *);
extern s32 collision_hit_material(void);
extern MobyReactionVars *moby_get_reaction_vars(Moby *);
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
    return &coll_hit.point;
}

static __inline__ vu0_q *hit_place(void) {
    return &coll_hit.f30;
}

static __inline__ vu0_q *hit_normal(void) {
    return &coll_hit.normal;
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
static __inline__ void set_depth(MobyMotion *b, vu0_q *at) {
    vu0_q saved[3];
    vu0_q sum, root;
    f32 depth;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(vu0_sub_xyz(*at, *hit_point()), *hit_normal()), vu0_ones(), acc);
    saved[0] = sum;
    depth = vu0_read_x(sum);
    sum = vu0_sum_acc(vu0_mul(*hit_normal(), *hit_normal()), vu0_ones(), acc);
    root = vu0_sqrt(sum, saved + 1);
    b->fF8 = 1.0f - depth / vu0_read_x(root) / b->radius;
    b->hit_normal = *hit_normal();
    b->hit_point = *hit_point();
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
s32 moby_motion_collide(Moby *moby, MobyMotion *motion, s32 slide) {
    vu0_q at;
    s32 mask;
    s32 result;
    s32 pushed;
    s32 i;

    motion->hit_moby = 0;
    if (motion->flags & 4) {
        func_0047EB58();
    }
    if (motion->f5C != 0) {
        motion->f5C->collision = 0;
    }
    if (motion->f4C != 0) {
        if (motion->f4C->state == 0xFE) {
            motion->f4C = 0;
        } else if (motion->f4C->state == 0xFD) {
            motion->f4C = 0;
        } else {
            motion->f4C->collision = 0;
        }
    }
    mask = 4;
    if (motion->f32 >= 3) {
        if (motion->flags & 0x4000) {
            mask |= 0x10;
        }
    } else if (motion->flags & 0x2000) {
        mask |= 0x10;
    }
    if (motion->flags & 1) {
        mask |= 2;
    }
    result = 0;
    for (i = 0; i < 4; i++) {
        s32 kind;

        pushed = 0;
        at = vu0_add_xyz(motion->velocity, moby->position);
        at = vu0_add_z(at, vu0_float_x(motion->radius + motion->f10));
        motion->f36++;
        if (!coll_sphere_push(&at, motion->radius, mask, moby)) {
            break;
        }
        kind = collision_hit_material();
        if ((motion->flags & 0x1000) && !(mask & 0x20) && kind >= 0 && ((motion->f1C >> kind) & 1)) {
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
            velocity = motion->velocity;
            speed = dot(velocity, line, &acc);
            unit = line;
            reach = speed;
            if (reach < 0.0f) {
                if (z_of(&line) >= 0.707f) {
                    motion->fCC = vec_z(velocity) * 1.5f;
                    take_from(&motion->velocity, resized(line, reach));
                } else {
                    reach = speed * -(moby_get_reaction_vars(moby)->f2C + 1.0f);
                    add_to(&motion->velocity, resized_at(&unit, reach));
                }
            }
        } else {
            motion->fF8 = 0.0f;
            motion->fFC = -1;
            motion->hit_moby = coll_hit.moby;
            if (coll_hit.moby != 0 && coll_hit.f1C < 0) {
                *hit_place() = vu0_min_z(*hit_place(), vu0_float_x(vu0_lane_z(at)));
            }
            motion->velocity = vu0_add_apart_xyz(motion->velocity, vu0_sub_xyz(*hit_place(), at));
            pushed = 1;
        }
        result |= pushed;
    }
    if (result) {
        f32 speed = length_xy(motion->velocity);

        if (speed > motion->fBC) {
            motion->velocity = vu0_scale_xyz(motion->velocity, vu0_float_x(motion->fBC / speed));
        } else {
            motion->fBC = speed;
        }
    }
    if (motion->f4C != 0) {
        motion->f4C->collision = motion->f4C->moby_class->collision;
    }
    if (motion->f5C != 0 && moby->collision != 0) {
        motion->f5C->collision = motion->f5C->moby_class->collision;
    }
    if (motion->flags & 4) {
        func_0047EB50();
    }
    return result;
}
