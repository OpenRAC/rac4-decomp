/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf12 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 state;
    u8 pad68[0xBC - 0x68];
    s16 class_id;
    u8 padBE[2];
    vu0_q axes[3];
} Object;

typedef struct {
    u8 pad0[0x1B0];
    vu0_q basis[4];
    u8 pad1F0[0x2B0 - 0x1F0];
    Object *body;
    u8 pad2B4[4];
    void *driver;
    void *passenger;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[4];
    u8 airborne;
    u8 pad2E1;
    s16 air_frames;
    u8 pad2E4[4];
    f32 health;
} Vehicle;

typedef struct {
    u8 pad0[0x2D0];
    Vehicle *vehicle;
    u8 pad2D4[2];
    u8 f2D6;
    u8 pad2D7[9];
    f32 spring_angle[4];
    u8 pad2F0[0x308 - 0x2F0];
    s16 f308;
    u8 pad30A[2];
    f32 ride_offset;
    u8 f310;
    u8 pad311;
    u8 f312;
    u8 contact_mask;
    u16 f314;
    u8 pad316[4];
    s16 f31A;
    u8 pad31C[0x336 - 0x31C];
    u8 grounded_corners;
    u8 f337;
    u8 pad338[0x390 - 0x338];
    vu0_q corner_push[4];
    vu0_q push_total;
    vu0_q down_direction;
    f32 spring_height[4];
    u8 pad400[0x720 - 0x400];
    f32 f720;
    u8 f724;
} Vars;

typedef struct {
    u8 pad0[0x18];
    Object *moby;
    u8 pad1C[4];
    vu0_q position;
    u8 pad30[0x10];
    vu0_q f40;
} Hit;

extern Hit D_0023EF40;
extern vu0_q coll_hit_point;
extern vu0_q coll_hit_normal[];
extern u8 D_002234D0[8];
extern f32 hover_spring_lengths[4];
extern vu0_q hover_vehicle_spring_points[];
f32 hover_vehicle_spring_travel[4] = { -0.5f, -0.5f, -0.5f, -0.5f };
f32 hover_spring_rest[4] = { 0.54f, 0.54f, 0.23f, 0.23f };
vu0_q *hover_vehicle_spring_points_ptr = hover_vehicle_spring_points;
extern vu0_q vector_turn_toward(void *, vu0_q, vu0_q, s32, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 func_L00_00699630(void *, vu0_q, vu0_q, s32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern void hero_clear_last_attacker(void *);
extern void vehicle_event_send(void *, u32, u16, s32);

/* The number 1 in the x lane. */
static __inline__ vu0_q one_x(void) {
    return vu0_const_x(0x3F800000);
}

static __inline__ void set_vector(vu0_q *v, vu0_q x) {
    *v = x;
}

static __inline__ void add_vector(vu0_q *sum, vu0_q v) {
    *sum = vu0_add_xyz(*sum, v);
}

static __inline__ f32 raised_at(const vu0_q *v, f32 height) {
    return vu0_lane_z(*v) + height;
}

static __inline__ vu0_q way_from(const vu0_q *to, vu0_q from) {
    return vu0_sub_xyz(*to, from);
}

static __inline__ void sub_vector(vu0_q *sum, vu0_q v) {
    *sum = vu0_sub_xyz(*sum, v);
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Lowers a point by z. */
static __inline__ void lower(vu0_q *v, vu0_q z) {
    *v = vu0_sub_z(*v, z);
}

static __inline__ f32 settle(Object *body, f32 gap) {
    if (gap < 0.0f) {
        /* FAKEMATCH: do while (0), its loop notes are a barrier for sched.c: the zero that is returned is made
         * behind the store. */
        do {
            body->position = vu0_sub_z(body->position, vu0_float_x(gap));
        } while (0);
        return 0.0f;
    }
    return gap;
}

static __inline__ vu0_q read_from(const vu0_q *p) {
    return *p;
}

static __inline__ void flat_row(vu0_q *v, const vu0_q *m) {
    *v = m[1];
    *v = vu0_set_z(*v, vu0_const_x(0));
    vu0_normalize(v);
}

static __inline__ vu0_q up_axis(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q r[1];

    a = vu0_mul(a, b);
    r[0] = vu0_sum_lo_xyz(a, vu0_ones());
    return vu0_read_x(r[0]);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);

    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ s32 is_below(f32 a, f32 b) {
    return a < b;
}

/* Presses the four springs of a vehicle: probes the ground under each corner and gathers their push and height. */
void hover_vehicle_update_springs(Vars *vars) {
    vu0_q bottom, top, normal, side, work;
    vu0_q *axes;
    s32 coasting;
    Vehicle *vehicle;
    Object *body;
    s32 is_local;
    f32 total;
    vu0_q drift;
    s16 rejected_corners;
    s32 acc;
    vu0_q above;
    vu0_q below;
    s32 i;

    coasting = vars->f312;
    vehicle = vars->vehicle;
    body = vehicle->body;
    total = 0.0f;
    is_local = (vehicle->flags >> 2) & 1;
    axes = body->axes;
    drift = vu0_scale_xyz(up_axis(), vu0_const_x(0xBB449BA6));
    vars->down_direction = vector_turn_toward(D_002234D0, up_axis(), axes[2], 1, 0, 0.5f, 0.0f);
    if (vars->f310 != 0) {
        /* FAKEMATCH: do while (0), final.c aligns the label behind a loop note (the nop at 00498E4C). */
        do {
            body->position = vu0_add_z(body->position, vu0_load_x(vars->ride_offset));
        } while (0);
        vars->f310 = 0;
    }
    vars->f312 = 0;
    vars->contact_mask &= 0xF0;
    vehicle->airborne = 1;
    vars->grounded_corners = 0;
    vars->f724 = 0;
    if (is_local) {
        vehicle->flags |= 0x800;
    }
    rejected_corners = 0;
    for (i = 0; i < 4; i++) {
        vu0_q *rows = body->axes;

        below = vars->down_direction;
        below = vu0_scale_xyz(below, vu0_load_x(hover_spring_lengths[i]));
        work = hover_vehicle_spring_points_ptr[i];
        work = vu0_set_z(work, vu0_load_x(hover_spring_rest[i]));
        top = vu0_turn_point_acc(work, read_from(body->axes), rows[1], rows[2], read_from(&body->position), acc);
        bottom = top;
        sub_vector(&bottom, below);
        set_vector(&above, vars->down_direction);
        above = vu0_scale_xyz(above, one_x());
        add_vector(&top, above);
        if (coll_test_line(&top, &bottom, 0xC26, body, 0)) {
            s32 surface;
            s32 kind;
            f32 gap;
            f32 height;
            f32 rest;
            f32 depth;
            f32 ratio;
            vu0_q push;
            vu0_q face;

            vars->grounded_corners++;
            vars->contact_mask |= 1 << i;
            surface = collision_hit_material();
            kind = -1;
            if (D_0023EF40.moby != 0) {
                kind = D_0023EF40.moby->class_id;
                if (is_local && kind != 0x1981 && kind != 0x261F && kind != 0x20E8 && kind != 0x20E9 && kind != 0x2075
                    && kind != 0x2554) {
                    vehicle->flags &= 0xFFFFF7FF;
                }
            }
            if (surface == 14) {
                /* FAKEMATCH: do while (0), flow.c counts i once more inside a loop, which gives it $s6 in front of
                 * the pointer into f2E0. */
                do {
                    vars->f724 |= 1 << i;
                } while (0);
                vars->f720 = raised_at(&coll_hit_point, 0.12f);
            }
            if (body->state == 9 || vehicle->health > 0.0f) {
                if (surface == 13 || surface == 3 || surface == 11) {
                    if (D_0023EF40.moby == 0 || kind != 0x10C4) {
                        rejected_corners++;
                        vars->grounded_corners--;
                        continue;
                    }
                }
            }
            normal = work = coll_hit_normal[0];
            vu0_normalize(&normal);
            face = normal;
            if (vec_z(face) < 0.7f) {
                continue;
            }
            vehicle->airborne = 0;
            work = way_from(&coll_hit_point, top);
            gap = length(work) - 1.0f;
            gap = settle(body, gap);
            /* FAKEMATCH: do while (0), its loop notes are a barrier for sched.c: load and subtraction stay in front
             * of the turn. */
            do {
                rest = hover_spring_rest[i];
                height = rest - gap;
            } while (0);
            push = turned(face, vehicle->basis);
            if (vec_z(face) > 0.0f) {
                push = vu0_scale_y(push, vu0_float_x(1.0f - vec_z(face) * vec_z(face) * 0.6f));
            }
            depth = hover_spring_lengths[i] - gap;
            ratio = depth / hover_spring_lengths[i];
            /* FAKEMATCH: two equal arms. The disc keeps the compare (slti $a0, $s6, 2 in front of the divide) and
             * schedules what follows as a block of its own; jump2 merges the arms after the second scheduling pass. */
            if (i < 2) {
                depth *= 0.0175f;
            } else {
                depth *= 0.0175f;
            }
            if (vars->f312 != 0 && i >= 2 && vars->f31A >= 0x26) {
                depth *= 0.5f;
            }
            push = vu0_scale_xyz(push, vu0_float_x(depth));
            work = push;
            add_vector(&vars->corner_push[i], work);
            /* FAKEMATCH: do while (0), flow.c counts depth and ratio once more inside a loop; without it the
             * constant 0.12 loses $f24. */
            do {
                depth *= ratio * (ratio * 0.2f);
            } while (0);
            work = vu0_scale_xyz(up_axis(), vu0_float_x(depth));
            add_vector(&vars->push_total, work);
            vars->spring_height[i] = height;
            if (i >= 2) {
                vu0_q *up;
                vu0_q *way;

                flat_row(&side, rows);
                up = body->axes;
                gap = dot(up[1], face);
                work = vu0_sub_xyz(up[1], vu0_scale_xyz(face, vu0_float_x(gap)));
                vu0_normalize(&work);
                way = body->axes;
                depth = 1.0f - ratio;
                gap = func_L00_00699630(D_002234D0, work, way[1], 1);
                depth *= depth;
                depth = 1.0f - depth;
                if ((u8)is_below(vu0_lane_z(work), vu0_lane_z(way[1]))) {
                    gap = -gap;
                }
                gap = lerp_float_pal(gap, gap * 0.75f, depth);
                gap = gap > 0.34906584f ? 0.34906584f : gap;
                gap = gap < -0.34906584f ? -0.34906584f : gap;
                math_approach(&vars->spring_angle[i], gap, 0.041887905f);
            }
        } else {
            if (coasting == 0 || vehicle->air_frames >= 0x9) {
                add_vector(&vars->corner_push[i], drift);
            }
            math_approach(&vars->spring_height[i], hover_vehicle_spring_travel[i], 0.080000006f);
            if (i >= 2 && vehicle->air_frames >= 0xd) {
                math_approach(&vars->spring_angle[i], 0.0f, 0.03141593f);
            }
        }
        total += (hover_spring_lengths[i] - vars->spring_height[i]) / hover_spring_lengths[i];
    }
    if (rejected_corners >= 2 && vars->grounded_corners == 0) {
        vars->f314 |= 8;
        if (body->state != 9 && body->state != 10) {
            if (vehicle->driver != 0) {
                hero_clear_last_attacker(vehicle->driver);
            }
            if (vehicle->passenger != 0) {
                hero_clear_last_attacker(vehicle->passenger);
            }
            if (is_local) {
                vehicle_event_send(vehicle, 0xFFFFFFFF, 0xD, -1);
            }
        } else {
            vars->f2D6 = 0x96;
        }
    }
    if (is_local && vars->grounded_corners < 3 && vars->f337 != 0) {
        vehicle->flags &= 0xFFFFF7FF;
    }
    if (coasting && vehicle->airborne != 0 && vehicle->air_frames < 0x25) {
        vars->f312 = 1;
    }
    if (vars->f308 == 0) {
        vars->f310 = 1;
        math_approach(&vars->ride_offset, (1.0f - total * 0.25f) * -0.4f, 0.040000003f);
        /* FAKEMATCH: do while (0), final.c aligns the label behind a loop note (the nop at 00499734). */
        do {
            lower(&body->position, vu0_load_x(vars->ride_offset));
        } while (0);
    }
}
