/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Rider {
    u8 pad0[0xBC];
    s16 class_id;
} Rider;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xB8 - 0x21];
    Rider *parent;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 rotation[3];
} Moby;

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(Rider *);
    u8 pad10[0x1C - 0x10];
    f32 (*get_heading)(Rider *);
    u8 pad20[0x40 - 0x20];
    vu0_q *(*get_velocity)(Rider *);
} Calls;

typedef struct {
    u8 pad0[0x10];
    f32 ground_height;
    f32 support_height;
    f32 f18;
    s16 surface_kind;
    u8 f1E;
    u8 f1F;
    u8 pad20[0x30 - 0x20];
    f32 slope_factor;
    u8 pad34[0x38 - 0x34];
    u8 is_hopping;
    u8 pad39[0x3C - 0x39];
    f32 stick_amount;
    u8 pad40[0x4C - 0x40];
    Calls *vehicle_ops;
    u8 pad50[0x270 - 0x50];
    vu0_q foot_points[4];
    u8 pad2B0[0x3F8 - 0x2B0];
    f32 turn_velocity;
    u8 pad3FC[0x420 - 0x3FC];
    vu0_q f420;
} Vars;

extern u8 screen_mirror_enabled;
extern vu0_q collision_hit_point[];
extern f32 math_atan2(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void angle_approach_accel(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void walker_update_heading_axes(Moby *, Vars *);
extern s32 walker_trace_first_hit(vu0_q, vu0_q);
extern void walker_slide_on_slippery(Moby *, Vars *);
extern s32 walker_collide_ground(Moby *, Vars *);
extern void walker_physics_step(Moby *, Vars *, s32);
extern void walker_update_burning_ground(Moby *, Vars *);
extern void walker_check_sunk(Moby *, Vars *);
extern f32 walker_ground_height(vu0_q, s32 *, f32);
extern s32 walker_is_wreck_sinking(Moby *);
extern s32 walker_surface_is_safe(s32);
extern void walker_update_legs(Moby *, Vars *);
extern void walker_jump(Moby *, Vars *, f32);
extern void walker_update_airborne_feet(Moby *, Vars *);
extern void walker_check_step_climb(Moby *, Vars *);
extern void squad_mobys_hide_collision(Rider *);
extern void squad_mobys_restore_collision(Rider *);

/* The smaller of two floats. */
static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

/* The larger of two floats. */
static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* The product of three floats. */
static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

/* A value divided by a whole. */
static __inline__ f32 share(f32 value, f32 whole) {
    return value / whole;
}

/* True when the first value is less than the second. */
static __inline__ s32 lower(f32 a, f32 b) {
    s32 r = a < b;

    return (u8)r;
}

/* True when the first value is at most the second. */
static __inline__ s32 no_more(f32 a, f32 b) {
    s32 r = a <= b;

    return (u8)r;
}

/* The length of the x and y parts of a vector. */
static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
}

/* The length of the x and y parts of a stick vector. */
static __inline__ vu0_q stick_length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    return vu0_sqrt_into(sum, saved, sum);
}

/* The squared length of the x and y parts of a vector. */
static __inline__ vu0_q square_xy(vu0_q v) {
    vu0_q saved[2];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return saved[0];
}

/* True when the x or y of a vector is not zero. */
static __inline__ s32 is_set(vu0_q v) {
    s32 set = 0;

    if (vec_x(v) != 0.0f || vec_y(v) != 0.0f) {
        set = 1;
    }
    return (u8)set;
}

/* True when there is no stick input, or the moby is in state 3 and the flag at +0x38 is set. */
static __inline__ s32 is_idle(Moby *moby, Vars *vars, vu0_q v) {
    s32 idle = 0;

    if ((vec_x(v) == 0.0f && vec_y(v) == 0.0f) || (moby->state == 3 && vars->is_hopping != 0)) {
        idle = 1;
    }
    return (u8)idle;
}

/* The scalar product of two vectors. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return saved[0];
}

/* The dot product of two vectors, the product and its first sum as one step. */
static __inline__ vu0_q flat_dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_dot_sum(a, b, vu0_ones());
    return saved[0];
}

/* A vector scaled to a given length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Stores a vector scaled to length 1. */
static __inline__ void unit_into(vu0_q *r, const vu0_q *v) {
    *r = *v;
    vu0_normalize(r);
}

/* A vector in memory scaled to length 1. */
static __inline__ vu0_q unit(const vu0_q *v) {
    /* FAKEMATCH: the first value of r is dead and flow removes its store. While gcse runs, that store stands in front of the
     * load of *v, so PRE does not join the load with the one of the idle test: the disc loads *way again. */
    vu0_q r = vu0_zero_r();

    unit_into(&r, v);
    return r;
}

/* The cross product of a vector with the up vector. */
static __inline__ vu0_q across(vu0_q v, vu0_q up) {
    vu0_q side = v;

    vu0_cross_onto(&side, up);
    return side;
}

/* A copy of a vector in memory. */
static __inline__ vu0_q same(const vu0_q *v) {
    return *v;
}

/* The length of the x and y parts of a velocity. */
static __inline__ vu0_q speed_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_sqrt_into(sum, saved, sum);
}

/* Builds a three-row rotation basis from three angles about x, y and z. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* A zero in x. */
static __inline__ vu0_q zero_x(void) {
    return vu0_const_x(0);
}

/* A vector without its z. */
static __inline__ vu0_q level(vu0_q v) {
    return vu0_set_z(v, zero_x());
}


/* Moves a ridden walker for one frame: jumps and side hops, speeds up along the stick and slows
   sideways drift, turns it, and sets it on the ground. */
void walker_drive_step(Moby *moby, Vars *vars, vu0_q *stick, s32 buttons) {
    Calls *calls = vars->vehicle_ops;
    vu0_q *velocity;
    vu0_q offset, up, flat, next, low, high, part;
    f32 top_speed, accel, decel, speed_along;
    f32 amount; /* the height of a ground point, then the speed along the ground */

    low = vu0_pair_const_q(0, 0);
    high = vu0_pair_const_q(0x3F800000, 0);
    up = vu0_join(low, high);
    velocity = calls->get_velocity(moby->parent);
    if (walker_is_wreck_sinking(moby)) {
        return;
    }
    if (moby->parent->class_id != 0x2722) {
        squad_mobys_hide_collision(moby->parent);
    }
    vu0_store_x(&vars->stick_amount, stick_length(*stick));
    if (moby->state == 3) {
        buttons = 0; /* FAKEMATCH: never read again; the arm must exist for gcse, which puts its copy of a zero lane there */
    } else if (moby->parent->class_id != 0x2722) {
        s32 near;

        if (vars->f1E != 0) {
            buttons &= ~0x40;
        }
        if (vars->f1F != 0) {
            if (!(buttons & 0x40) || vars->f1F >= 2) {
                vars->f1F--;
            }
            buttons &= ~0x40;
        }
        near = 0;
        if (walker_surface_is_safe(vars->surface_kind)) {
            if (vars->stick_amount > 0.0f || vu0_read_x(square_xy(*velocity)) > 0.0f) {
                vu0_q from;
                s32 surface;

                next = level(*velocity);
                next = vu0_scale_xyz(next, vu0_const_x(0x41A00000));
                from = moby->position;
                part = vu0_add_xyz(from, next);
                if (walker_trace_first_hit(from, part)) {
                    offset = vu0_sub_xyz(collision_hit_point[0], moby->position);
                } else {
                    offset = vu0_sub_xyz(part, moby->position);
                }
                offset = vu0_scale_xyz(offset, vu0_const_x(0x3F733333));
                if (vars->ground_height - walker_ground_height(vu0_add_xyz(offset, moby->position), &surface, 1.5f) > 3.0f) {
                    if (walker_surface_is_safe(surface) && vars->stick_amount > 0.95f) {
                        buttons |= 0x40;
                    } else {
                        buttons |= 0x80000000;
                    }
                    near = 1;
                }
            }
        }
        if (buttons & 0x80000040) {
            f32 rate, height;

            rate = vu0_read_x(length_xy(*velocity));
            rate = share(rate, 0.10000001f);
            rate = share(rate, vars->slope_factor);
            rate = smaller(rate, 1.0f);
            height = lerp_float(4.0f, 3.5f, rate);
            if (is_set(*stick)) {
                offset = unit(stick);
                speed_along = vu0_read_x(dot(*velocity, offset));
                part = vu0_scale_xyz(offset, vu0_float_x(speed_along));
                *velocity = vu0_sub_xyz(*velocity, part);
                if (buttons < 0) {
                    part = vu0_neg_xyz(part);
                    part = resized(part, 0.06666667f);
                    height = 1.0f;
                } else {
                    f32 scale;
                    f32 factor;

                    if (near) {
                        factor = 1.25f;
                        scale = 1.0f;
                    } else {
                        factor = 1.5f;
                        scale = 1.0f;
                    }
                    top_speed = paced(vars->stick_amount, 0.10000001f, factor);
                    part = vu0_resize_copy(*stick, top_speed);
                    height *= scale;
                }
                *velocity = vu0_add_xyz(*velocity, part);
            }
            vars->is_hopping = 0;
            walker_jump(moby, vars, height);
            sound_play_moby(3, 0, moby);
        } else if ((buttons & 3) != 0 && (buttons & 3) != 3) {


            walker_update_heading_axes(moby, vars);
            if (buttons & 1) {
                offset = vars->f420;
            } else {
                offset = vu0_neg_xyz(vars->f420);
            }
            if (screen_mirror_enabled) {
                offset = vu0_neg_xyz(offset);
            }
            speed_along = vu0_read_x(dot(*velocity, offset));
            part = vu0_scale_xyz(offset, vu0_float_x(speed_along));
            *velocity = vu0_sub_xyz(*velocity, part);
            part = vu0_scale_xyz(offset, vu0_const_x(0x3EAEEEF0));
            *velocity = vu0_add_xyz(*velocity, part);
            vars->is_hopping = 1;
            walker_jump(moby, vars, 2.0f);
            vars->f18 = 1.5f;
            sound_play_moby(3, 0, moby);
        }
    }
    flat = *velocity;
    vu0_set_z_onto(flat, zero_x());
    if (moby->state == 3) {
        vars->slope_factor = 1.0f;
        top_speed = vars->stick_amount * 0.10000001f;
    } else {
        f32 high = vars->support_height;
        f32 low = high;
        f32 grade;
        s32 i;

        for (i = 0; i < 4; i++) {
            amount = vu0_lane_z(vars->foot_points[i]);

            if (lower(amount, low)) {
                low = amount;
            }
            if (lower(high, amount)) {
                high = amount;
            }
        }
        grade = (high - low) * 0.5f;
        grade = smaller(grade, 1.0f);
        grade = larger(grade, 0.0f);
        vars->slope_factor = 1.0f - grade * 0.3f;
        top_speed = paced(vars->stick_amount, 0.10000001f, vars->slope_factor);
    }
    if (moby->state == 3) {
        decel = 0.00055555557f;
        if (vars->is_hopping != 0) {
            decel = 0.006666667f;
        }
    } else {
        decel = 0.0016666667f;
        if (moby->parent->class_id == 0x2722) {
            decel = 0.00083333335f;
        }
    }
    {
        if (is_idle(moby, vars, *stick)) {
            vu0_read_x_to(amount, speed_of(flat));
            part = flat;
            part = vu0_resize_xy_same(&part, decel);
            part = same(&part);
            if (no_more(amount, vu0_read_x(length_xy(part)))) {
                next = vu0_zero_r();
            } else {
                next = vu0_sub_xyz(flat, part);
            }
        } else {
            vu0_q dir, side;
            f32 aside;

            dir = unit(stick);
            offset = same(&dir);
            if (moby->state == 3) {
                accel = 0.00083333335f;
            } else {
                if (moby->parent->class_id == 0x2722) {
                    accel = 0.0016666667f;
                } else {
                    accel = 0.0033333334f;
                }
            }
            speed_along = vu0_read_x(flat_dot(flat, dir));
            if (speed_along > top_speed) {
                speed_along -= decel;
                speed_along = larger(speed_along, top_speed);
            } else {
                speed_along += accel;
                speed_along = smaller(speed_along, top_speed);
            }
            side = across(dir, up);
            aside = vu0_read_x(flat_dot(flat, side));
            if (aside < 0.0f) {
                aside += 0.006666667f;
                aside = smaller(aside, 0.0f);
            } else {
                aside -= 0.006666667f;
                aside = larger(aside, 0.0f);
            }
            next = vu0_add_xyz(vu0_scale_xyz(dir, vu0_float_x(speed_along)), vu0_scale_xyz(side, vu0_float_x(aside)));
        }
    }
    *velocity = vu0_set_xy(*velocity, next);
    walker_slide_on_slippery(moby, vars);
    if (is_set(*velocity)) {
        moby->position = vu0_add_x(moby->position, vu0_float_x(vu0_lane_x(*velocity)));
        moby->position = vu0_add_y(moby->position, vu0_float_x(vu0_lane_y(*velocity)));
        if (moby->parent->class_id != 0x2722) {
            walker_collide_ground(moby, vars);
        }
    }
    {
        f32 heading;

        if (moby->state == 3) {
            accel = 0.00043633234f;
            decel = 0.00087266468f;
            top_speed = 0.017453294f;
        } else {
            accel = 0.00021816617f;
            decel = 0.00043633234f;
            top_speed = 0.0087266471f;
        }
        if (moby->parent->class_id != 0x2722 && calls->fC(moby->parent)) {
            if (vars->stick_amount > 0.0f) {
                heading = math_atan2(vu0_lane_x(offset), vu0_lane_y(offset));
            } else {
                heading = moby->rotation[2];
            }
            angle_approach_accel(&moby->rotation[2], heading, &vars->turn_velocity, accel, decel, top_speed, 0);
        } else {
            angle_approach_accel(&moby->rotation[2], calls->get_heading(moby->parent), &vars->turn_velocity, accel, decel, top_speed, 0);
        }
    }
    euler_basis(moby, moby->rotation);
    if (moby->state == 3) {
        walker_update_airborne_feet(moby, vars);
    } else {
        walker_update_legs(moby, vars);
    }
    if (moby->parent->class_id != 0x2722) {
        walker_check_step_climb(moby, vars);
    }
    walker_physics_step(moby, vars, 1);
    if (moby->parent->class_id != 0x2722) {
        walker_update_burning_ground(moby, vars);
        walker_check_sunk(moby, vars);
        squad_mobys_restore_collision(moby->parent);
    }
}
