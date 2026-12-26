/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Rider {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xBC - 0x21];
    s16 class_id;
} Rider;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xB8 - 0x21];
    Rider *parent;
    u8 padBC[0xE0 - 0xBC];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad0[0x2F0];
    f32 speed;
} Motion;

typedef struct {
    u8 pad0[8];
    Motion *(*get_motion)(Rider *);
    u8 padC[0x40 - 0xC];
    vu0_q *(*get_velocity)(Rider *);
} Calls;

typedef struct {
    u8 pad0[0x1C];
    s16 surface_kind;
    u8 pad1E[0x4C - 0x1E];
    Calls *vehicle_ops;
    u8 pad50[0xC8 - 0x50];
    s16 foot_surface[4];
    u8 padD0[0x2B0 - 0xD0];
    u8 foot_planted[4];
    u8 pad2B4[0x400 - 0x2B4];
    vu0_q surface_normal;
} Vars;

typedef struct {
    vu0_q q;
} Point;

extern vu0_q collision_hit_point[];
extern s32 coll_sphere_collision_pieces(vu0_q *, f32, s32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);
extern s32 collision_hit_material(void);
extern s32 surface_is_slippery(s32);
extern s32 walker_trace_first_hit(vu0_q, vu0_q);

/* Counts how many of the four flags at +0x2B0 are set. */
static __inline__ s32 count_set(Vars *vars) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (vars->foot_planted[i]) {
            count++;
        }
    }
    return count;
}

/* The vector in memory scaled to length 1. */
static __inline__ vu0_q unit_at(const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    return r;
}

/* A vector in memory minus another. */
static __inline__ vu0_q less(const vu0_q *a, vu0_q b) {
    return vu0_sub_xyz(*a, b);
}

/* The squared length of a vector. */
static __inline__ vu0_q square_length(vu0_q v) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_xyz(vu0_square(v), vu0_ones());
    return saved[0];
}

/* A vector of zeros. */
static __inline__ vu0_q zero_pair(void) {
    vu0_q pair = vu0_pair_const_q(0, 0);

    return pcpyld_asm(pair, pair);
}

/* A vector in memory with x, y and z scaled by 0.2. */
static __inline__ vu0_q fifth_of(const vu0_q *v) {
    vu0_q fifth = vu0_const_x(0x3E4CCCCD);
    vu0_q r = *v;

    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(r) : "j"(fifth));
    return r;
}

/* The scalar product of two vectors. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    return saved[0];
}

/* The length of a vector. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

/* The up axis, read back from the stack. */
static __inline__ vu0_q up_axis(void) {
    vu0_q saved[2];

    saved[0] = vu0_rotated_axis();
    return saved[0];
}

/* A point 8 units lower. */
static __inline__ vu0_q below(vu0_q v) {
    return vu0_sub_z(v, vu0_const_x(0x41000000));
}

/* Pushes a ridden moby out of the ground it touches, slows it along the surface, and records the kind and normal of that ground. */
s32 walker_collide_ground(Moby *moby, Vars *vars) {
    Point place;
    Rider *rider = moby->parent;
    Calls *calls = vars->vehicle_ops;
    s32 touched = 0;
    s32 water = 0;
    Motion *motion;
    vu0_q offset;
    s32 found = 0;
    vu0_q *velocity;
    s32 i;

    motion = calls->get_motion(rider);
    velocity = calls->get_velocity(rider);
    offset = moby->up_direction;
    offset = vu0_scale_xyz(offset, vu0_const_x(0x3F59999A));
    for (i = 0; i < 4; i++) {
        s32 hit;

        place.q = vu0_add_xyz(moby->position, offset);
        if (moby->parent->class_id != 0x2722 && coll_sphere_collision_pieces(&place.q, 1.5f, 0)) {
            vars->surface_kind = 12;
            water = hit = 1;
            found = 1;
            vars->surface_normal = unit_at(&collision_hit_point[2]);
        } else {
            hit = coll_sphere_push(&place.q, 1.5f, 6, 0);
            if (!hit) {
                hit = coll_sphere_push(&place.q, 1.0f, 5, 0) != 0;
            }
        }
        if (!hit) {
            break;
        }
        {
            s32 kind = collision_hit_material();
            vu0_q away;
            f32 push;

            touched = 1;
            if (surface_is_slippery(kind)) {
                vars->surface_kind = kind;
                found = 1;
                vars->surface_normal = unit_at(&collision_hit_point[2]);
            }
            moby->position = less(&collision_hit_point[1], offset);
            away = vu0_sub_xyz(collision_hit_point[0], moby->position);
            vu0_normalize(&away);
            push = vu0_read_x(dot(away, *velocity)) * 0.1f;
            *velocity = vu0_sub_xyz(*velocity, vu0_scale_xyz(away, vu0_float_x(push)));
            if (moby->state == 3) {
                continue;
            }
            if (rider->state != 2 && rider->state != 5) {
                continue;
            }
            if (count_set(vars) < 3) {
                continue;
            }
            if (vu0_lane_z(away) < -0.6f) {
                if (vu0_read_x(square_length(*velocity)) < 0.00027777781f) {
                    if (vec_z(*velocity) > 0.0f) {
                        *velocity = vu0_set_xy(*velocity, zero_pair());
                    } else {
                        qzero_r(velocity);
                    }
                } else {
                    vu0_q part = fifth_of(velocity);
                    vu0_q old = *velocity;

                    if (vec_z(part) > 0.0f) {
                        part = vu0_set_z(part, vu0_const_x(0));
                    }
                    *velocity = vu0_sub_xyz(old, part);
                }
            }
        }
    }
    if (motion) {
        vu0_store_x(&motion->speed, length(*velocity));
    }
    if (moby->parent->class_id == 0x2722) {
        vars->surface_kind = -1;
        vars->surface_normal = up_axis();
    } else if (!water && !found) {
        vu0_q base = vu0_add_xyz(moby->position, offset);

        if (walker_trace_first_hit(base, below(base))) {
            vars->surface_kind = collision_hit_material();
            vars->surface_normal = unit_at(&collision_hit_point[2]);
        } else {
            vars->surface_kind = -1;
            vars->surface_normal = up_axis();
        }
        if (!surface_is_slippery(vars->surface_kind)) {
            s32 count = 0;
            s32 j;

            for (j = 0; j < 4; j++) {
                if (surface_is_slippery(vars->foot_surface[j])) {
                    count++;
                }
            }
            if (count > 0) {
                vars->surface_kind = 12;
            }
        }
    }
    return touched;
}
