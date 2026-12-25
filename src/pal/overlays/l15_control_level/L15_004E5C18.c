/* cflags: @divpad -mvu0-use-vf0-vf4 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x18];
    f32 yaw;
} View;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x2EF0 - 0xB0];
    Moby *moby;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    View *view;
} Player;

typedef struct {
    u8 pad00[0x50];
    f32 health;
    s32 f54;
    u8 f58;
    u8 pad59[0x160 - 0x59];
    u8 f160[0x10];
    u8 f170[0x1D0 - 0x170];
    f32 pitch;
    f32 f1D4;
    f32 turn;
    u8 pad1DC[0x1F0 - 0x1DC];
    vu0_q speed;
    f32 spin[3];
    u8 pad20C[0x214 - 0x20C];
    Moby *target;
    Player *player;
    f32 f21C;
    f32 step;
    f32 lead;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 slot;
    u8 pad2D[3];
    u8 f30;
    u8 pad31[0x48 - 0x31];
    f32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 anim_flags;
    u8 pad56[0x6A - 0x56];
    u16 time;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 fBC;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 rot[3];
};

typedef struct {
    u8 pad00[0x10];
    vu0_q way;
    Moby *from;
} Hit;

typedef struct {
    u8 pad00[0x3C];
    Moby *moby;
} HitSlot;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
    s32 surface;
    vu0_q point;
} Contact;

s32 D_L15_00222218 = 0;

extern s32 game_frame_count[2];
extern Player *D_0021E738[2];
extern s32 D_0021E754;
extern s32 D_0021E758[2];
extern Contact D_0023EF40;
extern HitSlot D_0023EFC0[];

extern s32 func_004426C8(vu0_q *, f32, s32, Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern void func_00474148(Moby *, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern f32 func_004767E0(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_update_tint(Moby *, void *);
extern void func_00483248(Moby *, f32 *, Hit *);
extern void moby_update_status_effects(Moby *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern Player *func_00511CC0(s32);
extern Player *func_L00_00508A18(void);
extern void func_L00_006215A0__pal(void *, s32, s32);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern void func_L15_004E55D0(Moby *, vu0_q *, f32, f32);
extern void func_L15_004E6D10(Moby *);

/* The hit an object took, if any. */
static __inline__ Hit *hit_of(Moby *moby) {
    Hit *hit = 0;

    if (moby->slot != 0xFF && (&D_0023EFC0[0] + moby->slot)->moby == moby) {
        hit = moby_damage_get(moby, -1, 0);
    }
    return hit;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The distance between two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The direction from one point to another on the ground. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Adds a vector to a point. */
static __inline__ void add_to(vu0_q *point, vu0_q v) {
    *point = vu0_add_xyz(*point, v);
}

/* Whether a state has just begun; marks it as begun. */
static __inline__ s32 begins(Moby *moby) {
    s32 first = !(moby->fBE & 1);

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Turns the object smoothly towards its target, with a lead, and gives the direction of the target. */
static __inline__ f32 face(Moby *moby, Vars *vars) {
    f32 yaw = heading(moby->pos, vars->target->pos);
    f32 goal = func_00454328(heading(moby->pos, vars->target->pos), vars->lead);

    func_004767E0(&moby->rot[2], goal, &vars->f21C, 0.010053097f, 0.020106195f, 0.50265485f, 0);
    return yaw;
}

/* Looks for ground between one above and four below a point. */
static __inline__ void on_ground(Moby *moby) {
    vu0_q from, to;

    from = moby->pos;
    to = moby->pos;
    from = vu0_add_z(from, vu0_const_x(0x3F800000));
    to = vu0_sub_z(to, vu0_const_x(0x40800000));
    if (coll_test_line(&from, &to, 0, moby, 0) && D_0023EF40.surface >= 0) {
        moby->pos = vu0_max_z(moby->pos, vu0_float_x(vu0_lane_z(D_0023EF40.point)));
    }
}

/* Runs a bomb that is thrown out, lands, runs after its target and blows up beside it; a hit throws it away. */
void func_L15_004E5C18(Moby *moby) {
    Vars *vars = moby->vars;
    f32 damage;
    Hit *hit;

    if (moby->state != 0 && moby->state != 6) {
        func_L00_006215A0__pal(moby, 5, -1);
    }
    if (moby->state >= 1 && moby->state <= 4) {
        damage = 0.0f;
        hit = hit_of(moby);
        func_00483248(moby, &damage, hit);
        if (hit != 0 && damage > 0.0f) {
            func_00476080(&vars->health, 0.0f, damage);
            func_004E2EF0(4, 0, moby);
            if (vars->health == 0.0f) {
                f32 speed;

                vars->speed = hit->way;
                if (hit->from == 0) {
                    hit->from = D_0021E738[0]->moby;
                }
                speed = length_of(vars->speed);
                if (speed < 0.002f) {
                    f32 length = func_00472EB8(10.0f, 20.0f) * 0.020000001f;

                    vars->speed = vu0_resize_copy(vu0_sub_xyz(moby->pos, hit->from->pos), length);
                } else if (speed < 0.20000002f || speed > 0.40000004f) {
                    f32 scale = func_00472EB8(10.0f, 20.0f) * 0.020000001f / speed;

                    vars->speed = vu0_scale_xyz(vars->speed, vu0_float_x(scale));
                }
                vars->speed = vu0_max_z(vars->speed, vu0_const_x(0x3DF5C290));
                func_00474368(moby, 5, -1);
            }
        }
    }
    moby->slot = 0xFF;
    moby_update_tint(moby, vars->f160);
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        func_L15_004E6D10(moby);
        break;
    case 1:
        if (begins(moby) && D_0021E754 == 0) {
            if (D_0021E758[0] == 0) {
                vars->target = D_0021E738[0]->moby;
                vars->player = func_00511CC0(0);
            } else if (D_0021E758[0] == 1) {
                Player *first = func_00511CC0(0);
                Player *second = func_00511CC0(1);
                Moby *near = first->moby;
                Moby *far = second->moby;
                f32 to_first = ground_distance(near->pos, moby->pos);
                f32 to_second = ground_distance(far->pos, moby->pos);

                vars->target = to_first < to_second ? near : far;
                vars->player = to_first < to_second ? first : second;
            }
        }
        add_to(&moby->pos, vars->speed);
        vars->speed = vu0_add_z(vars->speed, vu0_const_x(0xBB83126F));
        if (vars->target != 0) {
            face(moby, vars);
        }
        if (func_004426C8(&moby->pos, 0.3f, 0, moby)) {
            Moby *other = D_0023EF40.moby;

            if (other != 0) {
                if (other == moby->parent) {
                    break;
                }
                if (other->parent != moby->parent) {
                    func_L15_004E55D0(moby, &moby->pos, 0.0f, 0.0f);
                    func_L15_004E6D10(moby);
                    return;
                }
                break;
            }
            moby->pos = D_0023EF40.point;
            on_ground(moby);
            func_00474368(moby, 2, -1);
        } else if (vec_z(moby->pos) <= 500.5f) {
            moby->pos = vu0_set_z(moby->pos, vu0_const_x(0x43FA4000));
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->target != 0) {
            face(moby, vars);
        }
        func_00474368(moby, 3, -1);
        break;
    case 3:
        if (begins(moby)) {
            if (moby->anim != 1) {
                func_00474148(moby, 1, 4, 0.0f);
            }
            moby->anim_flags |= 0x10;
        }
        if (vars->target != 0) {
            face(moby, vars);
        }
        if (moby->anim_flags & 2) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4: {
        f32 yaw;
        f32 size;
        f32 full = 0.15f; /* a variable: with -ffast-math a constant divisor becomes a multiplication, the disc divides */

        if (begins(moby)) {
            if (moby->anim != 2) {
                func_00474148(moby, 2, 4, 0.0f);
            }
            vars->lead = func_00472EB8(10.0f, 20.0f) * 0.017453292f;
            if (func_00454370(heading(vars->target->pos, moby->pos), vars->player->view->yaw) < 0.0f) {
                vars->lead = -vars->lead;
            }
        }
        yaw = face(moby, vars);
        func_00476080(&vars->step, 0.18f, 0.006f);
        size = vars->step / full;
        size = size > 2.0f ? 2.0f : size;
        size = size < 0.0f ? 0.0f : size;
        moby->f48 = size;
        add_to(&moby->pos, vu0_resize_copy(moby->basis[0], vars->step));
        on_ground(moby);
        if (D_L15_00222218 > game_frame_count[0] || D_L15_00222218 < game_frame_count[0] - 0x27) {
            if (ground_distance(moby->pos, vars->target->pos) < 1.5f) {
                func_004E2EF0(0, 0, moby);
                func_L15_004E55D0(moby, &moby->pos, 2.0f, vars->f58);
                func_L15_004E6D10(moby);
                D_L15_00222218 = game_frame_count[0];
            } else if (func_004426C8(&moby->pos, 0.5f, 0, moby) && D_0023EF40.moby != 0 && D_0023EF40.surface < 0) {
                func_004E2EF0(0, 0, moby);
                func_L15_004E55D0(moby, &moby->pos, 2.0f, vars->f58);
                func_L15_004E6D10(moby);
                D_L15_00222218 = game_frame_count[0];
            }
        }
        vars->pitch = func_00454208(ground_distance(moby->pos, vars->target->pos), vu0_lane_z(vars->target->pos) - vu0_lane_z(moby->pos));
        vars->turn = func_00454370(yaw, moby->rot[2]);
        break;
    }
    case 5: {
        vu0_q probe, next;

        if (begins(moby)) {
            vars->spin[0] = 0.0f;
            vars->spin[1] = func_00472F10(0.03141593f, 0.12566371f);
            vars->spin[2] = func_00472F10(0.015707964f, 0.12566371f);
        }
        next = moby->pos;
        next = vu0_add_xyz(next, vars->speed);
        vars->speed = vu0_sub_z(vars->speed, vu0_const_x(0x3BD1B718));
        moby->rot[0] = func_00454328(moby->rot[0], vars->spin[0]);
        moby->rot[1] = func_00454328(moby->rot[1], vars->spin[1]);
        moby->rot[2] = func_00454328(moby->rot[2], vars->spin[2]);
        probe = moby->pos;
        probe = vu0_add_xyz(probe, vu0_scale_xyz(moby->basis[2], vu0_const_x(0x3E99999A)));
        if (ground_distance(moby->pos, func_L00_00508A18()->position) > 100.0f || func_004426C8(&probe, 0.3f, 0, moby)) {
            func_004E2EF0(0, 0, moby);
            func_L15_004E55D0(moby, &moby->pos, 0.0f, 0.0f);
            func_L15_004E6D10(moby);
        } else {
            moby->pos = next;
        }
        break;
    }
    }
    moby->time++;
    if (moby->state != 6) {
        joint_layer_update(moby, vars->f170, 0, 0.0432f, 0.43200004f);
    }
    moby_update_status_effects(moby);
}
