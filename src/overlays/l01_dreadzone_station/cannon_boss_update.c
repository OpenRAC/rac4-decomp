/* cflags: -G16 @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 moby_flags;
    u8 pad46[0x4A];
    s32 f90;
} Class;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    u8 pad54[0x2F];
    u8 f83;
    u8 f84;
    u8 f85;
    u8 pad86[0xEA];
    vu0_q speed;
    u8 pad180[0x100];
    f32 health;
    s32 full;
    u8 blast_damage;
    u8 f289;
    u8 melee_damage;
    u8 f28B;
    u8 pad28C[0x84];
    vu0_q aim;          /* where its target is */
    Moby *target;
    u8 pad324[0x170];
    void *left_trail;
    u8 pad498[0x88];
    void *right_trail;
    u8 pad524[4];
    s32 shots;
    s32 f52C;
    vu0_q way;          /* the way of its charge, or the mean step of the target */
    s32 roars;
    s32 quiet;
    s32 corner;
    s32 f54C;
    s32 f550;
    s32 f554;
    s32 counted;
} CannonBossVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xE];
    f32 anim_frame;
    f32 anim_speed;
    u8 pad4C[8];
    u8 anim;
    u8 anim_flags;
    u8 pad56[0x13];
    u8 stage;
    u16 age;
    u8 pad6C[0x2C];
    s32 collision;
    u8 pad9C[0x10];
    CannonBossVars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 entered;
    u8 padBF;
    vu0_q basis[3];
    f32 turn[4];
};

typedef struct {
    u8 pad0[0x150];
    vu0_q step;
    u8 pad160[0x2C94];
    Moby *held;
    u8 pad2DF8[0x28];
    f32 health;
    u8 pad2E24[0xCC];
    Moby *moby;
} Player;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0x20];
    f32 shake_amplitude;
    u8 pad24[4];
    s32 shake_frames;
    s32 shake_elapsed;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} CameraShake;

typedef struct {
    u8 pad0[0x170];
    u8 *looks;
} ParticleTable;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern void callback_list_append(void *, void (*)(void *), void *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern s32 message_request(s16, s16, s16, s32, f32, f32, f32, f32);
extern void moby_delete(Moby *);
extern f32 moby_compute_anim_time(void *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void *moby_add_anim_layer(Moby *, s32, s32, s32, f32, s32, s32);
extern void moby_fade_out_anim_layer(void *, void *, s32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 moby_damage_sphere(Moby *, vu0_q, f32, f32, s32, f32, s32, s32, s32);
extern s32 moby_walk_to(Moby *, vu0_q, f32);
extern void moby_motion_set_speed_params(Moby *, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_motion_set_turn_rates(Moby *, f32, f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void particle_spawn_ray(vu0_q *, vu0_q *, s32, f32);
extern void sound_stop_moby_voices(Moby *, s32);
extern vu0_q vector_random_components_in_range(f32, f32);
extern s32 anim_passed_frame_mp(Moby *, f32);
extern void ui_menu_enter_pending_page_level(s32, s32, s32);
extern void func_L00_00658440(s32);
extern Moby *moby_1c9e_spawn(Moby *, vu0_q *, f32, f32, s32, f32, f32, u8, u8, f32, s16, s16, vu0_q *);
extern void blast_projectile_spawn(Moby *, vu0_q *, vu0_q *, f32, s32);
extern Moby *cannon_boss_shot_spawn(Moby *, Moby *, vu0_q, vu0_q, f32, f32);
extern void cannon_boss_init(void);
extern void cannon_boss_pre_update(Moby *);
extern void cannon_boss_reset_if_destroyed(Moby *, s32);
extern void cannon_boss_update_animation(Moby *);
extern void cannon_boss_die(Moby *, s32);
extern void cannon_boss_smooth_aim_angle(Moby *);
extern void cannon_boss_draw_joint_glow(void *);
extern s32 message_request_if_not_shown(s16, s16, s32);
extern s32 ball_damage_pushed_at_joint(Moby *, s32, f32, f32, s32, f32, s32, s32, s32);
extern s32 moby_mover_turn_to_yaw(Moby *, f32);
extern s32 moby_mover_turn_to_point(Moby *, vu0_q);
extern void moby_motion_move(Moby *, vu0_q, f32);
extern s32 game_state;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 draw_callbacks;
extern u8 D_00222B50[8];
extern Cuboid *level_cuboids;
extern s32 cannon_boss_hero_defeat_count;
extern CameraShake cameras;
extern ParticleTable particle_texture_table;
extern Player *hero_pointers[];

/* The length of v on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_dot_xyz(v, v), saved));
}

/* Adds a part of gap to v. */
static __inline__ void add_scaled(vu0_q *v, vu0_q *gap, vu0_q part) {
    *v = vu0_add_xyz(*v, vu0_scale_xyz(*gap, part));
}

/* Moves a place. */
static __inline__ void move_by(vu0_q *place, const vu0_q *step) {
    *place = vu0_add_xyz(*place, *step);
}

/* The way from one place to another. */
static __inline__ void between(vu0_q *way, const vu0_q *to, const vu0_q *from) {
    *way = vu0_sub_xyz(*to, *from);
}

/* Lays a way flat on the ground. */
static __inline__ void flatten(vu0_q *v) {
    *v = vu0_set_z(*v, vu0_const_x(0));
}

/*
 * The way of an angle on the ground, of a given length. Its w is never set: state 13 reads the vector
 * from the frame before anything is written there, on the disc too (sp+0x170).
 */
static __inline__ vu0_q way_of(f32 angle, f32 length) {
    vu0_q way;
    f32 lanes[2];
    s32 vf15;

    vu0_sin_cos(angle, lanes, vf15);
    way = vu0_set_xyz(way, vu0_join(vu0_pair_floats(lanes[1] * length, lanes[0] * length), vu0_pair_const(0, 0)));
    return way;
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->entered ^ 1) & 1;

    if (fresh != 0) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Whether the current step of its animation is over. */
static __inline__ s8 step_over(Moby *moby) {
    return moby->anim_flags & 2;
}

/* Starts an animation unless it runs already. */
static __inline__ void play(Moby *moby, u8 anim, s32 blend, f32 start) {
    if (moby->anim != anim) {
        moby_set_anim(moby, anim, blend, start);
    }
}

/* How far it has to turn to look at a place. */
static __inline__ f32 turn_to(Moby *moby, vu0_q place) {
    vu0_q from = moby->position;

    return angle_distance(moby->turn[2], math_atan2(vec_x(place) - vec_x(from), vec_y(place) - vec_y(from)));
}

/* Whether the target is near and in front of it. */
static __inline__ s32 in_front(Moby *moby, CannonBossVars *vars, f32 angle) {
    s32 r = 0;

    if (flat_length(vu0_sub_xyz(moby->position, vars->target->position)) < 14.0f && turn_to(moby, vars->aim) < angle) {
        r = 1;
    }
    return (u8)r;
}

/* How far away the target is on the ground. */
static __inline__ f32 target_far(Moby *moby, CannonBossVars *vars) {
    return flat_length(vu0_sub_xyz(moby->position, vars->target->position));
}

/* Says a line and stays quiet for a while. */
static __inline__ void speak(CannonBossVars *vars, s32 voice, s32 line) {
    message_request_if_not_shown(voice, line, 2);
    if (vars->quiet <= 1500) {
        vars->quiet = 2700;
    }
}

/* Roars every few times. */
static __inline__ void roar(CannonBossVars *vars, s32 times) {
    if (--vars->roars <= 0) {
        switch (rand_below(2)) {
        case 0:
            message_request(0x2AE3, 0x437, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            break;
        case 1:
            message_request(0x2AE9, 0x43D, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            break;
        }
        vars->roars = times;
    }
}

/* Counts a player who dies before it is hurt much. */
static __inline__ void count_defeat(Moby *moby, CannonBossVars *vars, f32 left) {
    play(moby, 0x10, 6, 0.0f);
    if (left < 0.95f) {
        cannon_boss_hero_defeat_count++;
    }
    vars->counted = 1;
}

/* The player it is after, or the entry behind the last one. */
static __inline__ Player *target_player(CannonBossVars *vars) {
    s32 i;
    Player *player;

    for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
        if (player != 0 && player->moby == vars->target) {
            break;
        }
    }
    return player;
}

/* The pieces of the sparks at its cannons: a large ember at place, made half the time; */
#define LARGE_EMBER(place, rgb, size) {                                                                            \
    if (func_00472560(2)) {                                                                                        \
        s32 spin = (s32)func_00472630(1.0f, -1.0f);                                                                \
                                                                                                                   \
        p = func_00492EC8(&place, D_00222B50, 10, 6, rgb, spin, size * 4.0f, 500.0f, 1.0f, 0.0f, 0.0f);            \
        if (p != 0) {                                                                                              \
            p[2] = D_00298958.looks[1];                                                                            \
        }                                                                                                          \
    }                                                                                                              \
}

/* a small ember at near; */
#define SMALL_EMBER(near, size) {                                                                                  \
    s32 spin = (s32)func_00472630(1.0f, -1.0f);                                                                    \
                                                                                                                   \
    p = func_00492EC8(&near, D_00222B50, 10, 0x7F, 0x804020, spin, size * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);         \
    if (p != 0) {                                                                                                  \
        p[3] = func_00472560(2) ? 0x48 : 0x44;                                                                     \
        p[2] = D_00298958.looks[0];                                                                                \
    }                                                                                                              \
}

/* and a streak that flies to place. */
#define STREAK(place) {                                                                                            \
    vu0_q from, back, to;                                                                                          \
                                                                                                                   \
    func_00472798(&from, 0.25f, 1.25f);                                                                            \
    to = place;                                                                                                    \
    move_by(&from, &to);                                                                                           \
    between(&back, &to, &from);                                                                                    \
    back = vu0_resize_at(&back, 0.075f);                                                                           \
    func_00494B40(&from, &back, 18, 1.0f);                                                                         \
}

/*
 * Updates the boss with the cannons: what it does in each of its states, from waiting and turning to the
 * player to its charge, its jump and the shots of both cannons. State 13 reads the w of a vector that is
 * never set, as on the disc (way_of).
 */
void cannon_boss_update(Moby *moby) {
    CannonBossVars *vars = moby->vars;
    vu0_q start;

    if (moby->state == 0) {
        cannon_boss_init();
    }
    cannon_boss_pre_update(moby);
    if (game_state == 2) {
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & ~0x1000;
        sound_stop_moby_voices(moby, 1);
        return;
    }
    moby->flags &= ~0x41;
    start = moby->position;
    moby->flags |= moby->class_->moby_flags & 0x1000;
    moby->collision = moby->class_->collision;
    switch (moby->stage) {
    case 0:
        if (vars->target != 0) {
            play(moby, 0x10, 6, 0.0f);
            moby_set_state(moby, 2, 1);
            ui_menu_enter_pending_page_level(0, 0x400, 1);
            func_L00_00658440(0x75AF);
        }
        break;
    case 1:
        if (vars->target == 0 && moby->state != 25) {
            moby_set_state(moby, 25, -1);
            if (moby->anim != 4 && moby->anim != 0) {
                moby_set_anim(moby, 0, 10, 0.0f);
            }
        }
        break;
    case 2:
        break;
    }
    switch (moby->state) {
    case 25:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        if (vars->target != 0) {
            moby_set_state(moby, 3, 1);
        }
        if (hero_pointers[0]->health <= 0.0f && vars->counted == 0) {
            f32 left = vars->health / (f32)vars->full;

            if (multiplayer_match_mode == 0 && coop_campaign_active == 1 && hero_pointers[1]->health <= 0.0f) {
                count_defeat(moby, vars, left);
            } else if (multiplayer_match_mode != 0 || coop_campaign_active != 1) {
                count_defeat(moby, vars, left);
            }
        }
        break;
    case 2:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        if (step_over(moby)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        moby_walk_to(moby, vars->aim, 0.16666667f);
        if (in_front(moby, vars, 0.2617994f)) {
            play(moby, 0xD, 10, 0.0f);
            moby_set_state(moby, 5, -1);
            vars->f85 = 2;
        }
        break;
    case 19:
        moby_walk_to(moby, vars->aim, 0.16666667f);
        if (in_front(moby, vars, 0.43633232f)) {
            play(moby, 0x19, 8, 0.0f);
            moby_set_state(moby, 20, -1);
            vars->f85 = 2;
        }
        break;
    case 20:
        vars->f85 = 2;
        if (enter_state(moby)) {
            speak(vars, 0x2AE5, 0x439);
        }
        moby_mover_turn_to_point(moby, vars->aim);
        if (step_over(moby)) {
            play(moby, 0x22, 8, 0.0f);
            moby_set_state(moby, 21, -1);
            moby->anim_flags |= 0x10;
        }
        break;
    case 21: {
        s32 moved = 0;
        f32 time;
        Player *player;

        vars->f85 = 2;
        time = moby_compute_anim_time(moby);
        vars->f83 = 1;
        if (time < 9.0f && time > 5.0f) {
            moby->anim_speed = 0.5f;
        } else {
            moby->anim_speed = 1.0f;
        }
        if (anim_passed_frame_mp(moby, 1.0f)) {
            vars->way = moby->basis[0];
            vars->way = vu0_resize_at(&vars->way, 1.1666667f);
        }
        if (time < 5.0f) {
            moved = 1;
            qzero(&vars->speed);
            moby_mover_turn_to_point(moby, vars->aim);
        }
        if (anim_passed_frame_mp(moby, 10.0f)) {
            vars->way = vu0_resize_copy(vars->way, length_of(vu0_sub_xyz(moby->position, vars->target->position)) / 11.0f);
            flatten(&vars->way);
        }
        player = target_player(vars);
        if (player != 0 && player->held != 0 && player->held == moby) {
            vars->f550 = 1;
        }
        if (time > 11.0f && time < 18.0f && player->held != moby) {
            vu0_q spot, high, lift, half, from, to;

            moved = 1;
            moby_motion_move(moby, vars->way, moby->turn[2]);
            spot = vu0_add_xyz(vu0_resize_copy(moby->basis[0], 3.0f), moby->position);
            ball_damage_pushed_at_joint(moby, 4, 1.25f, vars->melee_damage, 1, 2.0f, 0, 1, 0);
            lift = vu0_const_x(0x3FC00000);
            moby_damage_sphere(moby, moby->position, 2.15f, vars->melee_damage, 1, 2.0f, 0, 1, 0);
            moby_damage_sphere(moby, spot, 2.15f, vars->melee_damage, 1, 2.0f, 0, 1, 0);
            high = vu0_add_z(spot, lift);
            moby_damage_sphere(moby, high, 2.15f, vars->melee_damage, 1, 2.0f, 0, 1, 0);
            moby_damage_sphere(moby, vu0_add_z(high, lift), 2.15f, vars->melee_damage, 1, 2.0f, 0, 1, 0);
            half = vu0_resize_copy(vars->way, 0.5f);
            from = vu0_add_xyz(moby->position, half);
            to = from;
            from = vu0_add_z(from, vu0_const_x(0x3F000000));
            to = vu0_sub_z(to, vu0_const_x(0x40A00000));
            if (coll_test_line(&from, &to, 2, moby, 0) && collision_hit_material() == 4) {
                moby->position = start;
            }
        }
        if (!moved) {
            qzero(&vars->speed);
            moby_mover_turn_to_yaw(moby, moby->turn[2]);
        }
        if (step_over(moby)) {
            qzero(&vars->speed);
            if (step_over(moby) && target_far(moby, vars) < 12.0f) {
                moby_set_state(moby, 13, -1);
                play(moby, 0x1D, 6, 0.0f);
            } else {
                turn_to(moby, vars->aim);
                moby_set_state(moby, 3, -1);
            }
            if (vars->f550 != 0) {
                vars->f550 = 0;
                moby_set_state(moby, 8, -1);
                play(moby, 5, 6, 4.0f);
            }
            vars->f83 = 0;
            moby->anim_flags &= ~0x10;
        }
        break;
    }
    case 14:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        if (step_over(moby)) {
            moby_set_state(moby, 15, -1);
            play(moby, 0x24, 4, 0.0f);
        }
        break;
    case 15: {
        Cuboid *corner;

        vars->f85 = 2;
        corner = &level_cuboids[vars->corner];
        moby_motion_set_speed_params(moby, 0.011111111f, 0.011111111f, 0.5f, 0.5f, 0.4166667f, 0.4166667f, 0.73333335f);
        moby_motion_set_turn_rates(moby, 0.0069813174f, 0.0069813174f, 0.41887906f);
        vars->f50 |= 1;
        moby_walk_to(moby, corner->position, 0.5f);
        if (flat_length(vu0_sub_xyz(moby->position, corner->position)) < 2.0f) {
            moby_set_state(moby, 16, -1);
            vars->f50 &= ~1;
        }
        break;
    }
    case 16:
        vars->f85 = 2;
        moby_mover_turn_to_point(moby, vars->aim);
        if (turn_to(moby, vars->aim) < 0.2617994f) {
            moby_set_state(moby, 17, -1);
            play(moby, 0x25, 5, 0.0f);
            moby_motion_set_speed_params(moby, 0.0055555557f, 0.0055555557f, 0.083333336f, 0.16666667f, 0.06666667f, 0.06666667f, 0.18333334f);
            moby_motion_set_turn_rates(moby, 0.0039754724f, 0.0039754724f, 0.23852834f);
        }
        break;
    case 17:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        if (step_over(moby)) {
            moby_set_state(moby, 22, -1);
        }
        break;
    case 22:
        moby_walk_to(moby, vars->aim, 0.16666667f);
        if (turn_to(moby, vars->aim) < 0.2617994f) {
            moby_set_state(moby, 9, -1);
            play(moby, 0x11, 10, 0.0f);
            vars->f85 = 2;
        }
        break;
    case 13: {
        f32 time;

        if (enter_state(moby)) {
            qzero_r(&vars->speed);
        }
        vars->f85 = 2;
        if (enter_state(moby)) {
            speak(vars, 0x2AEB, 0x43F);
        }
        if (step_over(moby)) {
            if (vars->f54C != 0) {
                moby_set_state(moby, 9, -1);
                play(moby, 0x11, 10, 0.0f);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        if (anim_passed_frame_mp(moby, 31.0f)) {
            vu0_q place;

            moby_joint_world_position(moby, 1, &place);
            place = vu0_add_xyz(way_of(moby->turn[2], 0.5f), place);
            place = vu0_add_z(place, vu0_const_x(0x3FC00000));
            moby_1c9e_spawn(moby, &place, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &place, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &place, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &place, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
            moby_1c9e_spawn(moby, &place, 8.0f, 4.5f, 0, 0.0f, 2.75f, 0x7F, 0x30, 1.4f, 100, 75, 0);
        }
        if (anim_passed_frame_mp(moby, 33.0f)) {
            cameras.f40 = 0.1f;
            cameras.f48 = 90;
            cameras.shake_amplitude = 0.2f;
            cameras.shake_frames = 60;
            cameras.shake_elapsed = 0;
            moby_damage_sphere(moby, vu0_add_z(vu0_set_w(moby->position, vu0_w_bits(0x3F800000)), vu0_const_x(0x3F800000)), 9.0f,
                          vars->f28B, 1, 4.0f, 0, 1, 0);
        }
        time = moby_compute_anim_time(moby);
        if (time > 6.0f && time < 30.0f) {
            moby_mover_turn_to_point(moby, vars->aim);
        } else {
            moby_mover_turn_to_yaw(moby, moby->turn[2]);
        }
        break;
    }
    case 1:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        break;
    case 5:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (moby->age > 30) {
            play(moby, 0xE, 10, 0.0f);
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6: {
        Player *player;

        if (enter_state(moby)) {
            vars->f52C = 0;
            vars->way = *(vu0_q *)D_00222B50;
        }
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (moby->age > 200 && (moby->anim_flags & 2)) {
            play(moby, 0x19, 8, 0.0f);
            moby_set_state(moby, 20, -1);
            if (target_far(moby, vars) > 14.0f) {
                moby_set_state(moby, 19, -1);
            }
            if (target_far(moby, vars) < 10.0f) {
                moby_set_state(moby, 13, -1);
                play(moby, 0x1D, 6, 0.0f);
            }
            moby->anim_flags |= 0x10;
        }
        player = target_player(vars);
        {
            vu0_q gap = vu0_scale_xyz(player->step, vu0_const_x(0x40200000));

            between(&gap, &gap, &vars->way);
            add_scaled(&vars->way, &gap, vu0_const_x(0x3BF27BB3));
        }
        flatten(&vars->way);
        if (anim_passed_frame_mp(moby, 2.0f) || anim_passed_frame_mp(moby, 8.0f) || anim_passed_frame_mp(moby, 15.0f) ||
            anim_passed_frame_mp(moby, 20.0f) || anim_passed_frame_mp(moby, 26.0f)) {
            vu0_q hand, shot, gap;
            f32 frames;

            moby_joint_world_position(moby, 3, &hand);
            between(&gap, &vars->aim, &hand);
            frames = length_of(gap) / 0.8333334f;
            shot = vu0_sub_xyz(vu0_add_xyz(vars->aim, vu0_scale_xyz(vars->way, vu0_float_x(frames))), hand);
            shot = vu0_resize_at(&shot, 0.8333334f);
            blast_projectile_spawn(moby, &shot, &hand, vars->blast_damage, 0);
        }
        if (player != 0 && player->held != 0 && player->held->class_id == 0xEA5) {
            moby_set_state(moby, 7, -1);
            play(moby, 4, 6, 4.0f);
        }
        break;
    }
    case 7:
        if (enter_state(moby)) {
            roar(vars, 5);
        }
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        if (step_over(moby)) {
            play(moby, 0x19, 8, 0.0f);
            moby_set_state(moby, 20, -1);
            if (target_far(moby, vars) > 14.0f) {
                moby_set_state(moby, 19, -1);
            }
        }
        break;
    case 8:
        if (enter_state(moby)) {
            roar(vars, 3);
        }
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        if (step_over(moby)) {
            if (vars->f54C != 0) {
                moby_set_state(moby, 9, -1);
                play(moby, 0x11, 10, 0.0f);
            } else {
                moby_set_state(moby, 3, -1);
                play(moby, 0x15, 10, 0.0f);
            }
        }
        break;
    case 9:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (step_over(moby)) {
            moby_set_state(moby, 10, -1);
            play(moby, 0x12, 10, 0.0f);
            moby->anim_flags &= ~0x10;
        }
        break;
    case 10: {
        vu0_q place, near, offset;
        f32 size;
        s32 i, j;
        u8 *p;

        cannon_boss_smooth_aim_angle(moby);
        moby_mover_turn_to_point(moby, vars->aim);
        if (enter_state(moby)) {
            speak(vars, 0x2AE4, 0x438);
            vars->left_trail = moby_add_anim_layer(moby, moby->class_->f90, 0x12, 5, 0.0f, 5, 0xFF);
            vars->right_trail = moby_add_anim_layer(moby, moby->class_->f90, 0x12, 5, 0.0f, 6, 0xFF);
        }
        if (moby->age > 45) {
            vars->f85 = 2;
            if (vars->left_trail != 0) {
                moby_fade_out_anim_layer(moby, vars->left_trail, 10);
                vars->left_trail = 0;
            }
            if (vars->right_trail != 0) {
                moby_fade_out_anim_layer(moby, vars->right_trail, 10);
                vars->right_trail = 0;
            }
            moby_set_state(moby, 11, -1);
            play(moby, 0x13, 10, 0.0f);
        }
        moby_joint_world_position(moby, 3, &place);
        size = 294000.0f;
        LARGE_EMBER(place, 0x804020, size);
        offset = vector_random_components_in_range(0.0f, 0.01f);
        near = vu0_add_xyz(place, offset);
        for (i = 0; i < 2; i++) {
            SMALL_EMBER(near, size);
        }
        for (j = 0; j < 2; j++) {
            STREAK(place);
        }
        moby_joint_world_position(moby, 4, &place);
        LARGE_EMBER(place, 0x904020, size);
        offset = vector_random_components_in_range(0.0f, 0.01f);
        near = vu0_add_xyz(place, offset);
        for (i = 0; i < 2; i++) {
            SMALL_EMBER(near, size);
        }
        for (j = 0; j < 2; j++) {
            STREAK(place);
        }
        break;
    }
    case 11:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        vars->f85 = 2;
        cannon_boss_smooth_aim_angle(moby);
        if (anim_passed_frame_mp(moby, 12.0f)) {
            vu0_q hand, shot;

            vars->shots++;
            moby_joint_world_position(moby, 3, &hand);
            between(&shot, &vars->aim, &hand);
            shot = vu0_resize_at(&shot, 0.6666667f);
            cannon_boss_shot_spawn(moby, vars->target, hand, shot, 0.0f, vars->f289);
        }
        if (moby_compute_anim_time(moby) < 12.0f) {
            vu0_q place, near, offset;
            f32 size;
            s32 i;
            u8 *p;

            moby_joint_world_position(moby, 3, &place);
            size = 294000.0f;
            LARGE_EMBER(place, 0x804020, size);
            offset = vector_random_components_in_range(0.0f, 0.01f);
            near = vu0_add_xyz(place, offset);
            for (i = 0; i < 2; i++) {
                SMALL_EMBER(near, size);
            }
            STREAK(place);
            moby_joint_world_position(moby, 4, &place);
            LARGE_EMBER(place, 0x804020, size);
            offset = vector_random_components_in_range(0.0f, 0.01f);
            near = vu0_add_xyz(place, offset);
            SMALL_EMBER(near, size);
            STREAK(place);
        }
        if (step_over(moby)) {
            if (vars->shots > 3) {
                play(moby, 0xD, 10, 0.0f);
                moby_set_state(moby, 5, -1);
                vars->shots = 0;
                moby->anim_flags &= ~0x10;
            } else if (target_far(moby, vars) < 10.0f) {
                vars->shots = 0;
                moby_set_state(moby, 13, -1);
                play(moby, 0x1D, 6, 0.0f);
                moby->anim_flags &= ~0x10;
            }
        }
        break;
    case 18:
        moby_mover_turn_to_yaw(moby, moby->turn[2]);
        cannon_boss_smooth_aim_angle(moby);
        vars->f85 = 2;
        if (step_over(moby)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 23:
        if (vars->left_trail != 0) {
            moby_fade_out_anim_layer(moby, vars->left_trail, 10);
            vars->left_trail = 0;
        }
        if (vars->right_trail != 0) {
            moby_fade_out_anim_layer(moby, vars->right_trail, 10);
            vars->right_trail = 0;
        }
        vars->f85 = 2;
        moby->anim_flags |= 0x10;
        moby_mover_turn_to_point(moby, vars->aim);
        if (step_over(moby)) {
            cannon_boss_die(moby, 0);
            moby_delete(moby);
            return;
        }
        break;
    }
    cannon_boss_reset_if_destroyed(moby, 1);
    cannon_boss_update_animation(moby);
    callback_list_append(&draw_callbacks, cannon_boss_draw_joint_glow, moby);
}
