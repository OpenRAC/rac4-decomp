/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x85];
    u8 f85;
    u8 pad086[0x280 - 0x86];
    f32 f280;
    s32 f284;
    u8 f288;
    u8 f289;
    u8 f28A;
    u8 pad28B[0x310 - 0x28B];
    vu0_q goal;
    Moby *target;
    u8 pad324[0x520 - 0x324];
    Moby *orb;
    s32 sound;
    s32 stuck;
    s32 phase;
    vu0_q away;
    s32 f540;
    s32 f544;
    s32 f548;
    s32 f54C;
    s32 posts[4];
    vu0_q post;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 mode_flags;
    u8 pad36[0x38 - 0x36];
    u64 light_word;
    u8 pad40[0x48 - 0x40];
    f32 anim_speed;
    u8 pad4C[0x54 - 0x4C];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x67 - 0x56];
    u8 f67;
    u8 pad68;
    u8 state_type;
    u16 state_frames;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    void *pvars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    union {
        vu0_q q;
        f32 f[4];
    } fF0;
};

typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    u8 pad40[0x40];
} Post;

typedef struct {
    u8 pad00[0x100];
} Group;

typedef struct {
    u8 pad0000[0x2E20];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
} Hero;

typedef struct {
    u8 pad000[0xD78];
    Hero *hero;
    s32 fD7C;
} OrbVars;

typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} Settings;

typedef struct {
    u8 pad00[0xD4];
    u8 *fD4;
} Textures;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *owner;
} Voice;

extern s32 game_state;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern Group *moby_array[1];
extern Post *level_cuboids[1];
extern s32 D_00223EA0;
extern Settings cameras;
extern Textures particle_texture_table;
extern Hero *hero_pointers[];
/* Weak: L01_005086B0.c defines D_002227B0 too; the definition keeps the retail gp-relative access. */
f32 D_002227B0 = 3.5f;
f32 D_002227B4 = 4.0f;

extern f32 angle_add(f32, f32);
extern Voice *sound_from_handle(s16);
extern Moby *moby_spawn(s32, s32);
extern void moby_delete(Moby *);
extern f32 moby_compute_anim_time(Moby *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern void moby_set_anim_ntsc(Moby *, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void moby_walk_to(Moby *, vu0_q, f32);
extern void sound_keep_playing_on_moby(s32 *, Moby *, s32);
extern void sound_stop_moby_voices_ntsc(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 anim_passed_frame_mp(Moby *, f32);
extern u8 *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void ui_menu_enter_pending_page_level(s32, s32, s32);
extern void func_L00_00658440(s32);
extern void enemy_missile_spawn(Moby *, vu0_q, vu0_q, Moby *, s32, s32);
extern void shield_boss_revive_if_dead(Moby *, s32);
extern void func_L01_00506C78(Moby *);
extern void func_L01_00506CC8(Moby *, s32);
extern void shield_boss_init(Moby *);
extern s32 shield_boss_update(Moby *);
extern s32 ball_damage_pushed_at_joint_ntsc(Moby *, s32, f32, f32, s32, f32, s32, s32, s32);
extern s32 moby_mover_walk_to_facing_point(Moby *, vu0_q, f32, vu0_q);
extern s32 moby_mover_turn_to_point(Moby *, vu0_q);
extern s32 moby_set_anim_mask_bit(Moby *, s32, s32);
extern s32 moby_switch_is_satisfied(Group *);

/* The distance of two points on the ground. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    saved[1] = vu0_sqrt_slot_x(vu0_sum_xy(vu0_square(way)), &saved[0]);
    return vu0_read_x(saved[1]);
}

/* The distance of an object to a point on the ground. */
static __inline__ f32 distance_to(Moby *moby, vu0_q point) {
    return flat_distance(moby->position, point);
}

/* Marks the state as entered; whether it was not yet. */
static __inline__ s32 enter_state(Moby *moby) {
    s32 fresh = (moby->fBE ^ 1) & 1;

    if (fresh != 0) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Starts an animation that does not run yet. */
static __inline__ void set_animation(Moby *moby, s32 index, s32 blend, f32 frame) {
    if (moby->anim_id != index) {
        moby_set_anim_ntsc(moby, index, blend, frame);
    }
}

/* Frees the orb. */
static __inline__ void remove_orb(Vars *vars) {
    if (vars->orb != 0) {
        moby_delete(vars->orb);
        vars->orb = 0;
    }
}

/* Sets x and y to the direction of an angle, z to 0. */
static __inline__ void face(vu0_q *direction, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *direction = vu0_set_xyz(*direction, vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

/* Sets the z lane. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* The third row of a bone's matrix. */
static __inline__ vu0_q bone_axis(Moby *moby, s32 bone) {
    vu0_q rows[4];

    moby_joint_world_matrix(moby, bone, rows);
    return rows[2];
}

/* Clears the enabled parts and enables one. */
static __inline__ void show_part(Moby *moby, s32 part) {
    s32 i;

    for (i = 1; i < 0x21; i++) {
        moby_set_anim_mask_bit(moby, i, 0);
    }
    moby_set_anim_mask_bit(moby, part, 1);
}

typedef struct {
    u8 set;
} Flag;

/* Whether the target is close and there is no point to go to yet. */
static __inline__ u8 is_near_unset(Moby *moby, Vars *vars) {
    Flag flag;

    flag.set = 0;
    if (flat_distance(moby->position, vars->target->position) < 12.0f && vu0_lane_x(vars->away) == 0.0f) {
        flag.set = 1;
    }
    return flag.set;
}

/* Whether the point is reached, or the boss has been stuck for long. */
static __inline__ u8 is_there(Moby *moby, Vars *vars) {
    Flag flag;

    flag.set = 0;
    if (distance_to(moby, vars->away) <= 1.0f || vars->stuck >= 9) {
        flag.set = 1;
    }
    return flag.set;
}

/* Whether the boss walks but hardly moved. */
static __inline__ u8 is_stuck(Moby *moby, vu0_q before) {
    Flag flag;

    flag.set = 0;
    if (flat_distance(before, moby->position) < 0.080000006f && moby->state == 2) {
        flag.set = moby->state_frames >= 9;
    }
    return flag.set;
}

/* Sets a position. */
static __inline__ void set_place(vu0_q *place, vu0_q value) {
    *place = value;
}

/* Adds a way to a position. */
static __inline__ void move_by(vu0_q *position, vu0_q way) {
    *position = vu0_add_xyz(*position, way);
}

/* Holds the orb above the boss's hand. */
static __inline__ void hold_orb(Moby *moby, Vars *vars) {
    vu0_q rows[4];
    vu0_q from;

    moby_joint_world_position(moby, 9, &from);
    moby_joint_world_matrix(moby, 9, rows);
    move_by(&from, vu0_resize_copy(rows[2], 3.0f));
    from = vu0_sub_z(from, vu0_const_x(0x40000000));
    vars->orb->position = from;
    vars->orb->fF0.q = moby->fF0.q;
}

/* Updates the boss: it walks to the player or a post, strikes, fires and grows an orb above it. */
void shield_boss_run_states(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q before;
    vu0_q direction;

    if (moby->state == 0) {
        shield_boss_init(moby);
    }
    if (shield_boss_update(moby) != 0) {
        return;
    }
    if (game_state == 2) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        sound_stop_moby_voices_ntsc(moby, 1);
        return;
    }
    moby->mode_flags = (moby->mode_flags | 0x1000) & 0xFFBE;
    before = moby->position;
    switch (moby->state_type) {
    case 0:
        if (vars->target != 0) {
            ui_menu_enter_pending_page_level(0, 0x400, 1);
            func_L00_00658440(0x75AE);
            moby_set_state(moby, 2, 1);
        }
        break;
    case 2:
        break;
    case 1:
        if (vars->target == 0 && moby->state != 0x12 && vars->f548 == 0) {
            moby_set_state(moby, 0x12, -1);
            set_animation(moby, 3, 8, 0.0f);
            remove_orb(vars);
        }
        break;
    }
    switch (moby->state) {
    case 1:
        vars->f85 = 2;
        break;
    case 0x12:
        vars->f85 = 2;
        if (vars->target != 0) {
            moby_set_state(moby, 2, 1);
        }
        if (hero_pointers[0]->health <= 0.0f && moby->f67 == 0) {
            f32 part = vars->f280 / (f32)vars->f284;

            if (D_0021E8A4 == 0 && coop_campaign_active == 1 && hero_pointers[1]->health <= 0.0f) {
                remove_orb(vars);
                if (part < 0.95f) {
                    D_00223EA0++;
                }
                moby->f67 = 1;
            } else if (D_0021E8A4 != 0 || coop_campaign_active != 1) {
                remove_orb(vars);
                if (part < 0.95f) {
                    D_00223EA0++;
                }
                moby->f67 = 1;
            }
        }
        break;
    case 4:
        vars->f85 = 2;
        if (anim_passed_frame_mp(moby, 17.0f) != 0) {
            set_animation(moby, 0x1A, 4, 0.0f);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5: {
        Group *group;

        vars->f85 = 2;
        if (enter_state(moby)) {
            Post *post;
            f32 best;
            s32 i;

            vars->f548 = 1;
            post = &level_cuboids[0][vars->posts[0]];
            vars->post = post->f30;
            best = flat_distance(vars->goal, post->f30);
            for (i = 1; i < 4; i++) {
                post = &level_cuboids[0][vars->posts[i]];
                if (best < flat_distance(vars->goal, post->f30)) {
                    vars->post = post->f30;
                    flat_distance(vars->goal, post->f30);
                }
            }
        }
        if (1.5f < distance_to(moby, vars->post)) {
            moby_walk_to(moby, vars->post, 0.18f);
        } else if (vars->target != 0) {
            moby_mover_turn_to_point(moby, vars->goal);
        }
        group = vars->phase == 1 ? &moby_array[0][vars->f540] : &moby_array[0][vars->f544];
        if (moby_switch_is_satisfied(group) != 0 || moby->state_frames >= 0x14E) {
            vars->f548 = 0;
            moby_set_state(moby, 6, -1);
            set_animation(moby, 0x1F, 5, 0.0f);
            moby->anim_flags |= 0x10;
        }
        break;
    }
    case 6:
        vars->f85 = 2;
        math_approach(&D_002227B0, 3.5f, 0.32000002f);
        if (anim_passed_frame_mp(moby, 9.0f) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 7:
        vars->f85 = 2;
        math_approach(&D_002227B0, 3.5f, 0.32000002f);
        if (anim_passed_frame_mp(moby, 9.0f) != 0) {
            moby_set_state(moby, 0xC, -1);
            set_animation(moby, 3, 8, 0.0f);
        }
        break;
    case 2:
        if (enter_state(moby)) {
            vars->away = vu0_set_x(vars->away, vu0_const_x(0));
        }
        show_part(moby, 2);
        if (is_near_unset(moby, vars)) {
            vars->away = vu0_resize_copy(moby->basis[0], 5.0f);
            vars->away = vu0_add_xyz(vars->away, vars->target->position);
        }
        moby_compute_anim_time(moby);
        if (vec_x(vars->away) != 0.0f) {
            moby_walk_to(moby, vars->away, 0.18f);
        } else {
            moby_walk_to(moby, vars->goal, 0.18f);
        }
        if (is_there(moby, vars)) {
            vars->f85 = 2;
            moby_set_state(moby, 3, -1);
            moby->anim_speed = 1.0f;
        }
        ball_damage_pushed_at_joint_ntsc(moby, 0, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 1, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 2, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 3, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 3:
        if (enter_state(moby)) {
            vars->away = vu0_set_x(vars->away, vu0_const_x(0));
        }
        show_part(moby, 3);
        moby_compute_anim_time(moby);
        moby_walk_to(moby, vars->goal, 0.18f);
        if (distance_to(moby, vars->goal) < 6.0f) {
            vars->f85 = 2;
            moby->anim_flags &= 0x10;
            moby_set_state(moby, 9, -1);
            set_animation(moby, 4, 0xC, 0.0f);
            moby->anim_speed = 1.0f;
        }
        ball_damage_pushed_at_joint_ntsc(moby, 0, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 1, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 2, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 3, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 0xB:
        moby_mover_walk_to_facing_point(moby, vu0_add_xyz(vu0_resize_copy(moby->basis[1], -4.0f), moby->position), 0.16000001f, vars->goal);
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0xE, -1);
            set_animation(moby, 0x1B, 5, 0.0f);
            vars->f85 = 2;
        }
        if (anim_passed_frame_mp(moby, 3.0f) != 0 || anim_passed_frame_mp(moby, 8.0f) != 0 ||
            anim_passed_frame_mp(moby, 14.0f) != 0 || anim_passed_frame_mp(moby, 19.0f) != 0) {
            s32 i;

            for (i = 0; i < 2; i++) {
                vu0_q from;
                f32 yaw;

                moby_joint_world_position(moby, 7, &from);
                yaw = moby->fF0.f[2];
                face(&direction, angle_add(yaw, rand_range_signed(15.0f, 35.0f) * 0.017453292f));
                set_z(&direction, rand_range(0.0f, 25.0f) * 0.017453292f);
                direction = vu0_resize_at(&direction, 0.8000001f);
                enemy_missile_spawn(moby, from, direction, vars->target, rand_below(3), vars->f289);
                moby_joint_world_position(moby, 8, &from);
                yaw = moby->fF0.f[2];
                face(&direction, angle_add(yaw, rand_range_signed(15.0f, 35.0f) * 0.017453292f));
                set_z(&direction, rand_range(0.0f, 25.0f) * 0.017453292f);
                direction = vu0_resize_at(&direction, 0.8000001f);
                enemy_missile_spawn(moby, from, direction, vars->target, rand_below(3), vars->f289);
            }
        }
        break;
    case 0xC:
        vars->f85 = 2;
        set_animation(moby, 3, 8, 0.0f);
        if (moby->anim_flags & 2) {
            moby->anim_flags &= 0xEF;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 0xD:
        vars->f85 = 2;
        moby_mover_turn_to_point(moby, vars->goal);
        if (moby->state_frames >= 0x33) {
            moby_set_state(moby, 0xE, -1);
            set_animation(moby, 0x1B, 5, 0.0f);
        }
        break;
    case 0xE:
        vars->f85 = 2;
        moby_mover_turn_to_point(moby, vars->goal);
        math_approach(&D_002227B0, D_002227B4, 0.32000002f);
        if (moby->state_frames >= 0x33) {
            Moby *orb;
            OrbVars *orb_vars;
            Hero *hero;
            s32 n;
            vu0_q from;
            s32 i;

            moby_set_state(moby, 0xF, -1);
            set_animation(moby, 0x1C, 5, 0.0f);
            orb = moby_spawn(0x1AF1, 0xD80);
            moby_joint_world_position(moby, 9, &from);
            move_by(&from, vu0_resize_copy(bone_axis(moby, 9), 2.0f));
            orb->f30 = 0xFF;
            orb->f32_ = 0xFF;
            orb->f31 = 1;
            orb->parent = moby;
            orb->position = from;
            orb->fF0.q = moby->fF0.q;
            orb->light_word = moby->light_word;
            orb->position = vu0_add_xyz(vu0_resize_copy(moby->basis[2], 3.0f), orb->position);
            orb_vars = orb->pvars;
            for (n = 0; hero = hero_pointers[n], n < 10; n++) {
                if (hero != 0 && hero->moby == vars->target) {
                    break;
                }
            }
            orb_vars->hero = hero;
            cameras.f40 = 0.1f;
            cameras.f48 = 0x4B;
            cameras.f20 = 0.2f;
            cameras.f28 = 0x32;
            cameras.f2C = 0;
            orb_vars->fD7C = vars->f28A;
            vars->orb = orb;
            for (i = 0; i < 300; i++) {
                vu0_q place;
                vu0_q speed;
                s32 spin;
                u8 *spark;

                set_place(&place, moby->position);
                vector_random_speed(&speed, 0.6f, 0.70000005f);
                spin = rand_range_signed(2.0f, 3.0f);
                spark = func_L00_00617B48(&place, &speed, 0x32, 0, spin, 0x7F, 0x7F, 6,
                                          rand_range(0.8f, 1.25f) * 210000.0f, 2100.0f, 0.0f);
                if (spark != 0) {
                    spark[3] = 0x44;
                    spark[2] = particle_texture_table.fD4[0];
                }
                spin = rand_range_signed(2.0f, 3.0f);
                spark = func_L00_00617B48(&place, &speed, 0x32, 0x307C30, spin, 0x30, 0x30, 0,
                                          rand_range(0.8f, 1.25f) * 210000.0f * 1.25f, 4200.0f, 0.0f);
                if (spark != 0) {
                    spark[3] = 0x44;
                    spark[2] = particle_texture_table.fD4[0];
                }
            }
        }
        break;
    case 0xF:
        vars->f85 = 2;
        moby_mover_turn_to_point(moby, vars->goal);
        hold_orb(moby, vars);
        if (moby->state_frames >= 0xC9) {
            moby_delete(vars->orb);
            vars->orb = 0;
            moby_set_state(moby, 7, -1);
            set_animation(moby, 0x1F, 5, 0.0f);
            moby->anim_flags |= 0x10;
        }
        break;
    case 8:
        moby_mover_turn_to_point(moby, vars->goal);
        vars->f85 = 2;
        if (moby->anim_flags & 2) {
            moby->anim_flags &= 0x10;
            moby_set_state(moby, 9, -1);
            set_animation(moby, 4, 8, 4.0f);
        }
        ball_damage_pushed_at_joint_ntsc(moby, 4, 1.4f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 5, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 6, 0.75f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 9:
        vars->f85 = 2;
        if (moby->anim_flags & 2) {
            moby->anim_flags |= 0x10;
            if (vars->phase == 1 || vars->phase == 2) {
                moby_set_state(moby, 0xB, -1);
            } else if (vars->phase == 0) {
                moby_set_state(moby, 0xE, -1);
                set_animation(moby, 0x1B, 5, 0.0f);
                vars->f85 = 2;
            }
        }
        ball_damage_pushed_at_joint_ntsc(moby, 0, 0.5f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        ball_damage_pushed_at_joint_ntsc(moby, 2, 0.5f, (f32)vars->f288, 1, 1.0f, 0, 1, 0);
        break;
    case 0x10:
        if (enter_state(moby)) {
            func_L01_00506CC8(moby, 0);
            moby_delete(moby);
            return;
        }
        break;
    }
    if (vars->orb != 0) {
        sound_keep_playing_on_moby(&vars->sound, moby, 0x12);
    } else {
        Voice *voice = sound_from_handle(vars->sound);

        if (voice != 0 && moby == voice->owner && voice->f10 != 0) {
            sound_stop_handle(vars->sound);
            vars->sound = -1;
        }
    }
    shield_boss_revive_if_dead(moby, 1);
    func_L01_00506C78(moby);
    if (is_stuck(moby, before)) {
        vars->stuck++;
    } else if (moby->state == 2 && moby->state_frames >= 9) {
        vars->stuck--;
    }
    if (vars->stuck < 0) {
        vars->stuck = 0;
    }
}
