/* cflags: @divpad -mvu0-use-vf0-vf4 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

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
    u8 tint_state[0x10];
    u8 joint_layer[0x1D0 - 0x170];
    f32 pitch;
    f32 f1D4;
    f32 turn;
    u8 pad1DC[0x1F0 - 0x1DC];
    vu0_q speed;
    f32 spin[3];
    u8 pad20C[0x214 - 0x20C];
    Moby *target;
    Player *player;
    f32 yaw_speed;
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
    f32 anim_speed;
    u8 pad4C[0x54 - 0x4C];
    u8 anim;
    u8 anim_flags;
    u8 pad56[0x6A - 0x56];
    u16 time;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 class_id;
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

s32 D_00222168 = 0;

extern s32 game_frame_count[2];
extern Player *first_hero[2];
extern s32 is_multiplayer;
extern s32 local_play_mode[2];
extern Contact collision_hit;
extern HitSlot damage_queue[];

extern s32 coll_sphere_push(vu0_q *, f32, s32, Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 angle_approach_accel(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_update_tint(Moby *, void *);
extern void moby_resolve_hit_damage(Moby *, f32 *, Hit *);
extern void moby_update_status_effects(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Player *local_hero_get(s32);
extern Player *func_L00_00508518(void);
extern void ui_player_set_weapon_override_level(void *, s32, s32);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern void control_boss_shot_explode(Moby *, vu0_q *, f32, f32);
extern void chasing_bomb_deactivate(Moby *);

/* The hit an object took, if any. */
static __inline__ Hit *hit_of(Moby *moby) {
    Hit *hit = 0;

    if (moby->slot != 0xFF && (&damage_queue[0] + moby->slot)->moby == moby) {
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
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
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
    f32 goal = angle_add(heading(moby->pos, vars->target->pos), vars->lead);

    angle_approach_accel(&moby->rot[2], goal, &vars->yaw_speed, 0.0069813174f, 0.0139626348f, 0.418879062f, 0);
    return yaw;
}

/* Looks for ground between one above and four below a point. */
static __inline__ void on_ground(Moby *moby) {
    vu0_q from, to;

    from = moby->pos;
    to = moby->pos;
    from = vu0_add_z(from, vu0_const_x(0x3F800000));
    to = vu0_sub_z(to, vu0_const_x(0x40800000));
    if (coll_test_line(&from, &to, 0, moby, 0) && collision_hit.surface >= 0) {
        moby->pos = vu0_max_z(moby->pos, vu0_float_x(vu0_lane_z(collision_hit.point)));
    }
}

/* Runs a bomb that is thrown out, lands, runs after its target and blows up beside it; a hit throws it away. */
void chasing_bomb_update_l15(Moby *moby) {
    Vars *vars = moby->vars;
    f32 damage;
    Hit *hit;

    if (moby->state != 0 && moby->state != 6) {
        ui_player_set_weapon_override_level(moby, 5, -1);
    }
    if (moby->state >= 1 && moby->state <= 4) {
        damage = 0.0f;
        hit = hit_of(moby);
        moby_resolve_hit_damage(moby, &damage, hit);
        if (hit != 0 && damage > 0.0f) {
            math_approach(&vars->health, 0.0f, damage);
            sound_play_moby(4, 0, moby);
            if (vars->health == 0.0f) {
                f32 speed;

                vars->speed = hit->way;
                if (hit->from == 0) {
                    hit->from = first_hero[0]->moby;
                }
                speed = length_of(vars->speed);
                if (speed < 0.00166666682f) {
                    f32 length = rand_range(10.0f, 20.0f) * 0.0166666675f;

                    vars->speed = vu0_resize_copy(vu0_sub_xyz(moby->pos, hit->from->pos), length);
                } else if (speed < 0.16666667f || speed > 0.33333334f) {
                    f32 scale = rand_range(10.0f, 20.0f) * 0.0166666675f / speed;

                    vars->speed = vu0_scale_xyz(vars->speed, vu0_float_x(scale));
                }
                vars->speed = vu0_max_z(vars->speed, vu0_const_x(0x3DCCCCCE));
                moby_set_state(moby, 5, -1);
            }
        }
    }
    moby->slot = 0xFF;
    moby_update_tint(moby, vars->tint_state);
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        chasing_bomb_deactivate(moby);
        break;
    case 1:
        if (begins(moby) && is_multiplayer == 0) {
            if (local_play_mode[0] == 0) {
                vars->target = first_hero[0]->moby;
                vars->player = local_hero_get(0);
            } else if (local_play_mode[0] == 1) {
                Player *first = local_hero_get(0);
                Player *second = local_hero_get(1);
                Moby *near = first->moby;
                Moby *far = second->moby;
                f32 to_first = ground_distance(near->pos, moby->pos);
                f32 to_second = ground_distance(far->pos, moby->pos);

                vars->target = to_first < to_second ? near : far;
                vars->player = to_first < to_second ? first : second;
            }
        }
        add_to(&moby->pos, vars->speed);
        vars->speed = vu0_add_z(vars->speed, vu0_const_x(0xBB360B61));
        if (vars->target != 0) {
            face(moby, vars);
        }
        if (coll_sphere_push(&moby->pos, 0.3f, 0, moby)) {
            Moby *other = collision_hit.moby;

            if (other != 0) {
                if (other == moby->parent) {
                    break;
                }
                if (other->parent != moby->parent) {
                    control_boss_shot_explode(moby, &moby->pos, 0.0f, 0.0f);
                    chasing_bomb_deactivate(moby);
                    return;
                }
                break;
            }
            moby->pos = collision_hit.point;
            on_ground(moby);
            moby_set_state(moby, 2, -1);
        } else if (vec_z(moby->pos) <= 500.5f) {
            moby->pos = vu0_set_z(moby->pos, vu0_const_x(0x43FA4000));
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->target != 0) {
            face(moby, vars);
        }
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (begins(moby)) {
            if (moby->anim != 1) {
                moby_set_anim(moby, 1, 5, 0.0f);
            }
            moby->anim_flags |= 0x10;
        }
        if (vars->target != 0) {
            face(moby, vars);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4: {
        f32 yaw;
        f32 size;

        if (begins(moby)) {
            if (moby->anim != 2) {
                moby_set_anim(moby, 2, 5, 0.0f);
            }
            vars->lead = rand_range(10.0f, 20.0f) * 0.017453292f;
            if (angle_sub(heading(vars->target->pos, moby->pos), vars->player->view->yaw) < 0.0f) {
                vars->lead = -vars->lead;
            }
        }
        yaw = face(moby, vars);
        math_approach(&vars->step, 0.15f, 0.0041666669f);
        size = vars->step * 8.0f;
        size = size > 2.0f ? 2.0f : size;
        size = size < 0.0f ? 0.0f : size;
        moby->anim_speed = size;
        add_to(&moby->pos, vu0_resize_copy(moby->basis[0], vars->step));
        on_ground(moby);
        if (D_00222168 > game_frame_count[0] || D_00222168 < game_frame_count[0] - 0x2F) {
            if (ground_distance(moby->pos, vars->target->pos) < 1.5f) {
                sound_play_moby(0, 0, moby);
                control_boss_shot_explode(moby, &moby->pos, 2.0f, vars->f58);
                chasing_bomb_deactivate(moby);
                D_00222168 = game_frame_count[0];
            } else if (coll_sphere_push(&moby->pos, 0.5f, 0, moby) && collision_hit.moby != 0 && collision_hit.surface < 0) {
                sound_play_moby(0, 0, moby);
                control_boss_shot_explode(moby, &moby->pos, 2.0f, vars->f58);
                chasing_bomb_deactivate(moby);
                D_00222168 = game_frame_count[0];
            }
        }
        vars->pitch = math_atan2(ground_distance(moby->pos, vars->target->pos), vu0_lane_z(vars->target->pos) - vu0_lane_z(moby->pos));
        vars->turn = angle_sub(yaw, moby->rot[2]);
        break;
    }
    case 5: {
        vu0_q probe, next;

        if (begins(moby)) {
            vars->spin[0] = 0.0f;
            vars->spin[1] = rand_range_signed(0.0261799414f, 0.104719765f);
            vars->spin[2] = rand_range_signed(0.0130899707f, 0.104719765f);
        }
        next = moby->pos;
        next = vu0_add_xyz(next, vars->speed);
        vars->speed = vu0_sub_z(vars->speed, vu0_const_x(0x3B91A2B4));
        moby->rot[0] = angle_add(moby->rot[0], vars->spin[0]);
        moby->rot[1] = angle_add(moby->rot[1], vars->spin[1]);
        moby->rot[2] = angle_add(moby->rot[2], vars->spin[2]);
        probe = moby->pos;
        probe = vu0_add_xyz(probe, vu0_scale_xyz(moby->basis[2], vu0_const_x(0x3E99999A)));
        if (ground_distance(moby->pos, func_L00_00508518()->position) > 100.0f || coll_sphere_push(&probe, 0.3f, 0, moby)) {
            sound_play_moby(0, 0, moby);
            control_boss_shot_explode(moby, &moby->pos, 0.0f, 0.0f);
            chasing_bomb_deactivate(moby);
        } else {
            moby->pos = next;
        }
        break;
    }
    }
    moby->time++;
    if (moby->state != 6) {
        joint_layer_update(moby, vars->joint_layer, 0, 0.03f, 0.3f);
    }
    moby_update_status_effects(moby);
}
