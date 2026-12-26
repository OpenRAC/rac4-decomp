/* cflags: -ffast-math -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef union Vec {
    vu0_q q;
    f32 f[4];
} Vec;
typedef struct Hero Hero;
typedef struct Moby {
    char _p0[0x20];
    u8 state;
    char _p21[0x8B];
    struct Moby **pvars;
    char _pB0[0xC];
    s16 class_id;
} Moby;
typedef struct Pad {
    char _p0[0x1D4];
    s32 f1D4;
} Pad;
struct Hero {
    char _p0[0x20];
    vu0_q basis[4];
    char _p60[0x40];
    Vec position;
    char _pB0[0x80];
    Vec velocity;
    char _p140[0x10];
    vu0_q f150;
    char _p160[0x168];
    f32 ground_height;
    char _p2CC[0x2E];
    s16 f2FA;
    char _p2FC[0x74];
    s32 state_frames;
    char _p374[0xBE];
    u8 f432;
    char swim_surface[0x1C1];
    s16 strafe_timer;
    char _p5F6[2];
    f32 strafe_move_heading;
    char _p5FC[0x5C];
    f32 anim_frame;
    char _p65C[0x1124];
    f32 target_speed;
    f32 speed;
    char _p1788[0x358];
    s32 view_mode;
    char weapon_pullback_velocity[0x1C0];
    s32 jump_curve_end_frame;
    char _p1CA8[0x20];
    f32 jump_fall_gravity;
    char _p1CCC[4];
    vu0_q takeoff_position;
    char _p1CE0[0x20];
    f32 lowest_height;
    char _p1D04[8];
    u8 jump_landed_frames;
    u8 jump_curve_active;
    u8 jump_falling;
    char _p1D0F[5];
    f32 jump_air_speed;
    char _p1D18[4];
    s16 takeoff_frames;
    char _p1D1E[0x52];
    f32 jump_air_accel;
    f32 jump_air_decel;
    char _p1D78[0x18];
    f32 jump_gravity;
    s16 jump_wall_ahead;
    char _p1D96[2];
    s16 f1D98;
    char _p1D9A[0x296];
    s32 f2030;
    char _p2034[0x2BC];
    Moby *weapon_moby;
    char _p22F4[0x24];
    s32 weapon_id;
    char _p231C[0x2A8];
    f32 time_scale;
    char _p25C8[4];
    s32 state;
    char _p25D0[0x9D];
    u8 is_local;
    char _p266E[0x79A];
    f32 stick_amount;
    char stick_angle[0xE4];
    Moby *moby;
    char _p2EF4[0xC];
    Pad *pad;
};

extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern f32 seconds_per_frame_squared;
extern s32 is_online_game;
extern s32 water_areas;
extern s32 water_area_count;
extern Moby *found_mobys[];
extern Hero *hero_list[];

extern void mine_explode(Moby *, Hero *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 coll_sphere_mobys(vu0_q *, f32, s32, Moby *, s32);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern s32 moby_is_crate(Moby *);
extern void afterimage_update(s32 *, s32);
extern s32 pad_pressed_within(s32, s32, s32, Pad *);
extern void water_disturb_surface(s32, s32, s32, f32, f32, f32, f32);
extern void hero_spawn_particle_burst(Hero *, s32, s32, s32);
extern void hero_spawn_splash(Hero *, s32, s32, s32);
extern void hero_update_spark_and_smoke(Hero *);
extern s32 func_00515718(Hero *);
extern void hero_read_stick_movement(Hero *, s32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_set_velocity_from_speed(Hero *, f32);
extern void hero_update_vertical_speed(Hero *);
extern void hero_update_ground_movement(Hero *);
extern void hero_update_joint_leans(Hero *);
extern void hero_brake_ground_velocity(Hero *, f32);
extern void hero_get_point_ahead(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_offset_up(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_point_height(Hero *, vu0_q *);

/* Returns whether a is less than b. */
static inline s32 lower(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* Returns rate times amount times time. */
static inline f32 paced(f32 rate, f32 amount, f32 time) {
    return rate * amount * time;
}

/* Joins the xy pair and the zw pair into one vector. */
static inline vu0_q four(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Returns the length of v in the xy plane. */
static inline f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Returns v transformed by the matrix m. */
static inline vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];
    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Returns the hero pointer in slot index of the hero table. */
static inline Hero *hero_at(s32 index) {
    return *(Hero **)((index << 2) + (s32)hero_list);
}

// Updates the hero while he is in the air: speed and gravity, objects he jumps onto, steering, ledges, sounds and the landing.
void hero_air_update(Hero *hero) {
    s32 hit_count;
    f32 height;
    s32 i;

    if (hero->f1D98 != 0 && hero->f432 != 0) {
        hero->target_speed = hero->speed;
    } else if (hero->state == 0x67) {
        hero->target_speed = hero->speed;
        if (hero->jump_landed_frames != 0) {
            f32 most = paced(seconds_per_frame, 7.25f, hero->time_scale);
            hero->target_speed = most < hero->speed ? most : hero->speed;
        }
    } else {
        if (hero->jump_landed_frames != 0) {
            hero_read_stick_movement(hero, 0, paced(seconds_per_frame, 7.25f, hero->time_scale));
        }
        hero_read_stick_movement(hero, 0, hero->jump_air_speed);
    }
    if (is_online_game == 0 && vu0_lane_z(hero->velocity.q) <= 0.0f) {
        s32 count = coll_sphere_mobys(&hero->position.q, 0.05f, 1, hero->moby, 0);
        s32 k;

        for (k = 0; k < count; k++) {
            Moby *object = found_mobys[k];
            s32 unclaimed = 1;
            Hero *other;
            s32 j;

            if (object != 0 && object->state != 0xFE && object->state != 0xFD && object->class_id == 0x1099) {
                for (j = 0, other = hero_at(0); j < 10; other = hero_at(++j)) {
                    if (other != 0 && other->weapon_moby != 0 && other->weapon_moby->state != 0xFE && other->weapon_moby->state != 0xFD &&
                        other->weapon_id == 6 && other->weapon_moby->pvars != 0 && *other->weapon_moby->pvars == object) {
                        unclaimed = 0;
                        break;
                    }
                }
                if (unclaimed) {
                    mine_explode(object, hero, 0);
                }
            }
        }
    }
    if (hero->state == 0x12) {
        if (hero->state_frames == 0x14) {
            hero_spawn_splash(hero, 3, 0x10, 1);
            if (water_areas != 0) {
                water_disturb_surface(water_areas, water_area_count, 0, vec_x(hero->position.q), vec_y(hero->position.q), 0.4f, 0.35f);
            }
        }
        if (hero->anim_frame >= 4.0f && hero->anim_frame <= 7.0f) {
            hero_spawn_particle_burst(hero, 7, 0, 0);
        }
    }
    if (hero->state_frames == hero->takeoff_frames) {
        hero->takeoff_position = hero->position.q;
    }
    if (hero->jump_landed_frames != 0 ||
        (hero->state_frames < hero->takeoff_frames && hero->state != 0xB && hero->state != 0x10 && hero->state != 0xC &&
         hero->state != 0x11 && hero->state != 0x1B)) {
        f32 speed;
        f32 time;

        hero_turn_to_heading(hero, 0, paced(hero_motion_rate_scale, 0.015f, hero->time_scale), paced(hero_motion_rate_scale, 0.2f, hero->time_scale),
                      paced(seconds_per_frame, 15.009831f, hero->time_scale));
        speed = hero->speed;
        if (hero->jump_landed_frames >= 2) {
            hero->speed = speed * 0.4f;
        }
        if ((hero->strafe_timer != 0 || (hero->view_mode == 1 && pad_pressed_within(0x28, 2, 0, hero->pad) &&
                                 func_00515718(hero) != 1 && func_00515718(hero) != 0xF)) &&
            hero->state != 0x10) {
            hero_set_velocity_from_speed(hero, hero->strafe_move_heading);
        } else {
            hero_set_velocity_from_speed(hero, 99999.0f);
        }
        hero->speed = speed;
        if (hero->jump_landed_frames != 1) {
            hero_approach_speed(hero, hero->jump_air_accel, hero->jump_air_decel);
        }
        if (hero->jump_landed_frames != 0 && hero->pad->f1D4 != 0 && hero->f2FA != 0) {
            hero->speed = 0.0f;
        }
        if (hero->jump_landed_frames != 0) {
            hero_brake_ground_velocity(hero, hero->jump_air_decel);
        }
        time = hero->time_scale;
        if (hero->state == 9 && hero->state_frames < hero->takeoff_frames + 4) {
            hero_get_point_ahead(hero, &hero->velocity.q, &hero->velocity.q, paced(seconds_per_frame_squared, 16.0f, time) * hero->state_frames);
        }
        if (hero->state == 0xA && hero->state_frames < 0x22) {
            hero_get_point_ahead(hero, &hero->velocity.q, &hero->velocity.q, paced(seconds_per_frame_squared, 53.0f, hero->time_scale) * hero->state_frames);
        }
        if (hero->state_frames < 10 && hero->stick_amount > 0.2f) {
            vu0_q from, to;

            from = hero->position.q;
            hero_offset_up(hero, &from, &from, 0.5f);
            hero_get_point_ahead(hero, &to, &from, 0.95f);
            if (coll_test_line(&from, &to, 4, hero->moby, 0)) {
                hero->jump_wall_ahead = 1;
            }
        }
    } else {
        hero_update_ground_movement(hero);
        if (hero->state == 0x12) {
            f32 speed = length_xy(hero->velocity.q);
            f32 most = paced(seconds_per_frame, 3.7f, hero->time_scale);

            hero->velocity.q = vu0_resize_xy(&hero->velocity.q, most < speed ? most : speed);
        }
    }
    if (hero->ground_height > hero->lowest_height) {
        f32 next = hero->lowest_height + paced(seconds_per_frame, 6.0f, hero->time_scale);
        hero->lowest_height = hero->ground_height < next ? hero->ground_height : next;
    }
    height = vu0_lane_z(hero->position.q);
    if (lower(height, hero->lowest_height)) {
        hero->lowest_height = height;
    }
    if (hero->state_frames > hero->takeoff_frames && hero_get_point_height(hero, &hero->velocity.q) < 0.001f &&
        (hero->jump_curve_active == 0 || hero->jump_curve_end_frame < hero->state_frames) && hero->state_frames >= 0x12) {
        hero->jump_falling = 1;
        if (hero->jump_fall_gravity != 0.0f) {
            hero->jump_gravity = hero->jump_fall_gravity;
        }
    }
    hero_update_joint_leans(hero);
    if ((hero->is_local == 0 || hero->view_mode != 2) && (hero->state == 0x10 || hero->state == 0xD)) {
        afterimage_update(&hero->f2030, hero->state_frames < 0xD ? 0 : 2);
    }
    if ((hero->is_local == 0 || hero->view_mode != 2) && hero->state == 0x83) {
        afterimage_update(&hero->f2030, hero->state_frames < 0xE ? 0 : 2);
    }
    if (hero->state == 0x10 && hero->state_frames >= 9 && hero->anim_frame < 28.0f) {
        vu0_q point, push;

        point = four(vu0_pair_const_q(0x3F4CCCCD, 0), vu0_pair_const_q(0x3E99999A, 0));
        point = turned(point, hero->basis);
        point = vu0_add_xyz(point, hero->position.q);
        hit_count = coll_sphere_mobys(&point, 0.9f, 0, hero->moby, 0);
        if (hit_count != 0) {
            push = hero->f150;
            push = vu0_scale_xyz(push, vu0_const_x(0x40E00000));
            for (i = 0; i < hit_count; i++) {
                if (moby_is_crate(found_mobys[i])) {
                    moby_damage_queue_hit(found_mobys[i], hero->moby, 0x800, hero->position.q, push, 1.0f);
                }
            }
        }
    }
    if (hero->state == 0x38 && hero->jump_falling == 0 && lower(paced(seconds_per_frame, 1.5f, hero->time_scale), vu0_lane_z(hero->velocity.q))) {
        hero_update_spark_and_smoke(hero);
    }
    hero_update_vertical_speed(hero);
}
