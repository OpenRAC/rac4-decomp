/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad0[4];
    Moby *f4;
} Vehicle;

typedef struct {
    u8 pad0[0x8E];
    u8 f8E;
    u8 pad8F[0xE4 - 0x8F];
    s32 fE4;
    u8 padE8[8];
    f32 fF0;
    u8 padF4[0x130 - 0xF4];
    Moby *f130;
    u8 pad134[0x158 - 0x134];
    f32 f158;
    u8 pad15C[0x1B0 - 0x15C];
    f32 f1B0;
    u8 pad1B4[0x1C4 - 0x1B4];
    f32 f1C4;
    u8 pad1C8[0x672 - 0x1C8];
    u8 slot;
    u8 pad673[5];
    u8 mode;
    u8 pad679[0x685 - 0x679];
    u8 is_new;
    u8 last_mode;
    u8 pad687[0x6A6 - 0x687];
    s16 f6A6;
    u8 pad6A8[0x6BC - 0x6A8];
    Vehicle *f6BC;
    u8 pad6C0[0x6D8 - 0x6C0];
    s32 time;
    u8 pad6DC[4];
    vu0_q f6E0;
    vu0_q plane;
    u8 pad700[0x20];
    vu0_q f720;
    u8 pad730[0x754 - 0x730];
    f32 hover_offset;
    f32 f758;
    f32 f75C;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[0x69 - 0x28];
    u8 state_type;
    u8 pad6A[0x98 - 0x6A];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
    u8 padBE[2];
    vu0_q axes[3];
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x40];
    vu0_q fF0;
    u8 pad100[0x2C8 - 0x100];
    f32 ground_height;
    u8 pad2CC[0x1A60 - 0x2CC];
    vu0_q look_direction;
    u8 pad1A70[0x10];
    vu0_q aim_point;
    u8 pad1A90[0x25D4 - 0x1A90];
    s32 state_type;
    u8 pad25D8[0x2EF0 - 0x25D8];
    Moby *moby;
} Player;

typedef struct {
    u8 pad0[0x90];
    vu0_q forward;
    u8 padA0[0x1D0 - 0xA0];
    Moby *members[4];
    s32 flags[4];
} Squad;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x120 - 8];
    vu0_q f120;
} Motion;

extern s32 game_frame_count;
extern s32 current_level;
extern Player *current_hero;
extern s32 D_0021F218;
extern u8 D_00223220[4];
extern vu0_q cameras[];

extern s32 effect_has_owner(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern f32 func_00476080(f32 *, f32, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern Squad *squad_get_pal(void);
extern void moby_stop_action(Moby *, s32, s32);
extern s32 moby_get_action_pal(Moby *);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void moby_move_to_point_facing(Moby *, vu0_q, vu0_q, f32);

/* Puts the bot in another mode; the new mode is worked out twice, as on the disc. */
#define SET_MODE(vars, next)                                                                                           \
    if ((vars)->mode != (next)) {                                                                                      \
        (vars)->last_mode = (vars)->mode;                                                                              \
        (vars)->mode = (next);                                                                                         \
        (vars)->is_new = 1;                                                                                            \
        (vars)->time = 0;                                                                                              \
    }

#define dot_a(a, b, acc) vu0_stored_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

/* A vector, read by its address. */
static __inline__ vu0_q copy_of(const vu0_q *v) {
    return *v;
}
/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to) {
    return length(vu0_sub_xyz(to, from));
}

/* The length of v on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The square of the distance between two points on the ground. */
static __inline__ f32 flat_square(vu0_q from, vu0_q to) {
    vu0_q v = vu0_sub_xyz(to, from);

    return vu0_stored_x(vu0_sum_xy(vu0_mul(v, v)));
}

/* Takes a vector off another one. */
static __inline__ void take_off(vu0_q *v, const vu0_q *by) {
    *v = vu0_sub_xyz(*v, *by);
}

/* The distance of a point from the way between two others, which goes on before the first one. */
static __inline__ f32 way_distance(const vu0_q *point, const vu0_q *from, const vu0_q *to) {
    vu0_q diff;
    vu0_q along;
    vu0_q rel;
    s32 acc;
    f32 part, whole;

    diff = *to;
    take_off(&diff, from);
    copy_to(&along, &diff);
    rel = vu0_sub_xyz(*point, *from);
    part = dot_a(rel, along, acc);
    whole = dot_a(along, along, acc);

    if (whole <= part) {
        return distance(*point, *to);
    }
    return distance(vu0_add_xyz(*from, vu0_scale_xyz(along, vu0_float_x(part / whole))), *point);
}

/* The distance of a point from the line through two others. */
static __inline__ f32 line_distance(vu0_q point, vu0_q from, vu0_q to) {
    vu0_q along = vu0_sub_xyz(to, from);
    vu0_q rel = vu0_sub_xyz(point, from);
    s32 acc;
    f32 part = dot_a(rel, along, acc);
    f32 whole = dot_a(along, along, acc);

    return distance(vu0_add_xyz(from, vu0_scale_xyz(along, vu0_float_x(part / whole))), point);
}

/* The bearing of v on the ground. */
static __inline__ f32 heading(vu0_q v) {
    return math_atan2_pal(vec_x(v), vec_y(v));
}

/* The bearing of a point from another one. */
static __inline__ f32 heading_to(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* The same with the far point first. */
static __inline__ f32 heading_from(vu0_q to, vu0_q from) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}
/* The direction to the side of a line that a bearing is on. */
static __inline__ f32 side_of(f32 angle, f32 bearing) {
    if (angle_sub_pal(bearing, angle) < 0.0f) {
        return angle_sub_pal(angle, 1.5707964f);
    }
    return angle_add_pal(angle, 1.5707964f);
}

/* The float at p in the x lane. */
static __inline__ vu0_q load_at(const f32 *p) {
    return vu0_load_x(*p);
}

/* Lifts a point. */
static __inline__ void raise(vu0_q *v, vu0_q by) {
    *v = vu0_add_z(*v, by);
}

/* The point on the ground at an angle and a distance. */
static __inline__ vu0_q polar(vu0_q v, f32 angle, f32 r) {
    f32 sc[2];
    s32 vf15;

    vu0_sin_cos(angle, sc, vf15);
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(sc[1] * r, sc[0] * r), vu0_pair_const(0, 0)));
}

/* The direction to the side of v. */
static __inline__ vu0_q side_to(vu0_q v) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return vu0_cross_xyz(v, up[0], v);
}

/* Is the place more than 2 above pos? */
static __inline__ s32 is_above(vu0_q pos, vu0_q place) {
    return vec_z(pos) + 2.0f < vec_z(place);
}

/* Steers a bot that hovers: picks the mode it moves in, works out the place it wants to be at, sends it there, and when it
 * is stuck looks for a free way over, to the left or to the right of what is in front. offset is read before it is set, as
 * on the disc: only its w is left. */
void squad_bot_update_hover_movement(Moby *moby) {
    Vars *vars = moby->vars;
    Squad *squad = squad_get_pal();
    vu0_q place;
    vu0_q plane;
    vu0_q start;
    f32 speed;

    if (current_level == 11 && D_0021F218 == 2) {
        vars->f758 = 2.0f;
    }
    func_00476080(&vars->hover_offset, vars->f758, 0.10000001f);
    if (vars->f8E != 0) {
        SET_MODE(vars, rand_below_pal(2) ? 4 : 5);
        moby_stop_action(moby, moby_get_action_pal(moby), 0);
    }
    if (moby->state_type != 6 && vars->f6A6 == 0) {
        if (vars->mode < 4) {
            SET_MODE(vars, 0);
        }
        if (flat_square(moby->pos, current_hero->pos) < 3.0f) {
            SET_MODE(vars, 1);
        }
        if (squad->flags[vars->slot] & 2) {
            SET_MODE(vars, 2);
        } else if (moby->state_type == 2 && current_hero->state_type != 9) {
            f32 first = way_distance(&vars->plane, &current_hero->aim_point, &current_hero->pos);
            f32 second = way_distance(&vars->plane, &current_hero->aim_point, &cameras[0]);

            if (distance(moby->pos, current_hero->pos) * 0.5f + vars->f158 + 2.0f > fmin_asm(first, second)) {
                SET_MODE(vars, 3);
            }
        }
    }
    if ((moby->state == 0x13 && vars->f6BC->f4 != 0 && effect_has_owner(vars->f6BC->f4)) || moby->state == 1 || moby->state == 0x18) {
        SET_MODE(vars, 7);
    }
    place = vars->plane;
    start = vars->plane;
    plane = copy_of(&place);
    speed = vars->f75C;
    switch (vars->mode) {
    case 7:
        place = vu0_set_z(start, vu0_float_x(-vec_w(start) + vars->hover_offset));
        break;
    case 0:
        if (current_level == 5 && (u8)is_above(moby->pos, start)) {
            place = moby->pos;
            place = vu0_set_z(place, vu0_float_x(-vec_w(plane) + vars->hover_offset));
        } else {
            place = vu0_set_z(start, vu0_float_x(-vec_w(start) + vars->hover_offset));
        }
        place = vu0_max_z(place, vu0_float_x(vec_z(plane) - flat_length(vu0_sub_xyz(moby->pos, plane)) + vars->hover_offset));
        place = vu0_min_z(place, vu0_float_x(-vu0_lane_w(vars->plane) + vars->hover_offset));
        if (!(current_level == 11 && D_0021F218 == 2) && current_hero->state_type != 9 && moby->state_type != 6) {
            place = vu0_max_z(place, vu0_float_x(current_hero->ground_height - 2.0f));
        }
        break;
    case 1: {
        vu0_q offset;
        f32 angle, side, gap;

        if (vars->is_new) {
            vars->is_new = 0;
        }
        angle = heading(squad->forward);
        side = side_of(angle, heading_to(current_hero->pos, moby->pos));
        gap = 4.0f - line_distance(moby->pos, vu0_add_xyz(current_hero->fF0, squad->forward), current_hero->fF0);
        if (gap < 0.0f) {
            SET_MODE(vars, 0);
        }
        offset = vector_level_from_angle(D_00223220, gap, side);
        place = vu0_add_xyz(moby->pos, offset);
        speed = 0.6f;
        break;
    }
    case 2: {
        Moby *other;
        vu0_q dir;
        vu0_q offset;
        f32 angle, side, gap;

        if (vars->is_new) {
            vars->is_new = 0;
        }
        other = vars->slot == 0 ? squad->members[1] : squad->members[0];
        if (other == 0) {
            vars->mode = 0;
            other = current_hero->moby;
        }
        squad->flags[vars->slot] &= 0xFFFFFFFD;
        dir = moby_get_motion_vars_pal(other)->f120;
        angle = heading(dir);
        side = side_of(angle, heading_from(moby->pos, other->pos));
        gap = 4.0f - line_distance(moby->pos, vu0_add_xyz(other->pos, dir), other->pos);
        if (gap < 0.0f) {
            SET_MODE(vars, 0);
        }
        offset = vector_level_from_angle(D_00223220, gap, side);
        place = vu0_add_xyz(moby->pos, offset);
        speed = 0.6f;
        break;
    }
    case 3: {
        vu0_q offset;
        f32 angle, side, gap;

        if (vars->is_new) {
            vars->is_new = 0;
        }
        angle = heading(current_hero->look_direction);
        side = side_of(angle, heading_to(current_hero->pos, moby->pos));
        gap = 4.0f - line_distance(moby->pos, vu0_add_xyz(current_hero->fF0, current_hero->look_direction), current_hero->fF0);
        if (gap < 0.0f) {
            SET_MODE(vars, 0);
        }
        offset = vector_level_from_angle(D_00223220, gap, side);
        place = vu0_add_xyz(moby->pos, offset);
        speed = 0.6f;
        break;
    }
    case 4:
        if (vars->is_new) {
            vars->is_new = 0;
            place = vu0_sub_xyz(moby->pos, vu0_scale_xyz(moby->axes[1], vu0_const_x(0x40800000)));
            vars->f720 = vu0_sub_xyz(place, vu0_scale_xyz(moby->axes[0], vu0_const_x(0x40000000)));
        }
        place = vars->f720;
        place = vu0_set_z(place, vu0_float_x(vars->f1C4 + vars->hover_offset));
        break;
    case 5:
        if (vars->is_new) {
            vars->is_new = 0;
            place = vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->axes[1], vu0_const_x(0x40800000)));
            vars->f720 = vu0_sub_xyz(place, vu0_scale_xyz(moby->axes[0], vu0_const_x(0x40000000)));
        }
        place = vars->f720;
        place = vu0_set_z(place, vu0_float_x(vars->f1C4 + vars->hover_offset));
        break;
    case 6:
        if (vars->is_new) {
            vars->is_new = 0;
            vars->f720 = moby->pos;
            vars->f720 = vu0_add_z(vars->f720, vu0_const_x(0x40000000));
        }
        place = vars->f720;
        break;
    }
    place = vu0_max_z(place, vu0_float_x(vars->f1C4 + vars->hover_offset));
    moby_move_to_point_facing(moby, place, vars->f6E0, speed);
    vars->time++;
    if (vars->f130 != 0 && vars->f130->kind == 0x268B && vars->f130->state_type < moby->state_type) {
        Vars *other = vars->f130->vars;

        squad_get_pal()->flags[other->slot] |= 2;
    }
    if ((moby_get_motion_vars_pal(moby)->f4 & 0x200) && vars->time > 25) {
        vu0_q offset;
        vu0_q ahead;
        vu0_q side;

        moby->collision = 0;
        offset = polar(offset, vars->f1B0, vars->f158 * 2.0f);
        ahead = offset;
        side = side_to(ahead);
        if (vars->mode != 6) {
            vu0_q from, to;

            from = moby->pos;
            raise(&from, vu0_const_x(0x40000000));
            to = vu0_add_xyz(from, ahead);
            if (coll_test_line(&from, &to, 0x10, 0, 0) == 0) {
                SET_MODE(vars, 6);
            }
        }
        if (vars->mode != 4 && !(game_frame_count & 1)) {
            vu0_q from, to;

            from = vu0_add_xyz(moby->pos, side);
            raise(&from, load_at(&vars->fF0));
            to = vu0_add_xyz(from, ahead);
            if (coll_test_line(&from, &to, 0x10, 0, 0) == 0) {
                SET_MODE(vars, 4);
            }
        }
        if (vars->mode != 5) {
            vu0_q from, to;

            from = vu0_sub_xyz(moby->pos, side);
            raise(&from, load_at(&vars->fF0));
            to = vu0_add_xyz(from, ahead);
            if (coll_test_line(&from, &to, 0x10, 0, 0) == 0) {
                SET_MODE(vars, 5);
            }
        }
        if (vars->mode != 4 && game_frame_count % 2 == 1) {
            vu0_q from, to;

            from = vu0_add_xyz(moby->pos, side);
            raise(&from, load_at(&vars->fF0));
            to = vu0_add_xyz(from, ahead);
            if (coll_test_line(&from, &to, 0x10, 0, 0) == 0) {
                SET_MODE(vars, 4);
            }
        }
        vars->fE4 &= ~4;
        moby->collision = moby->class_->collision;
    } else if (vars->time > 150 || (moby_get_motion_vars_pal(moby)->f4 & 4)) {
        if (vars->mode != 0) {
            vars->fE4 &= ~4;
            vars->mode = 0;
        }
    }
}
