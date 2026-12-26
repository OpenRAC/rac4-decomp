/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x30];
    vu0_q pos;
    u8 pad40[0x30];
    vu0_q turn;
} Cuboid;

typedef struct {
    Cuboid *cuboids;
} Places;

typedef struct {
    vu0_q at;
} Spot;

typedef struct {
    u8 pad00[8];
    s32 first_cuboid;
    s32 second_cuboid;
    s32 look_at_index;
    u8 pad14[8];
    s32 timer;
    u8 pad20[0x80];
    s32 fA0;
    u8 padA4[0xC];
    s32 fB0;
    u8 padB4[0xC];
    f32 fC0;
} MissionStationVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x31];
    u8 mode;
    u8 pad68[0x30];
    s32 collision;
    u8 pad9C[0x10];
    MissionStationVars *vars;
    u8 padB0[0xE];
    u8 started;
    u8 padBF;
    vu0_q ahead;
    u8 padD0[0x20];
    f32 turn[4] __attribute__((aligned(16)));
} Moby;

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad000[0x14];
    HeroMethods *calls;
    u8 pad018[0x88];
    vu0_q pos;
    vu0_q turn;
    u8 pad0C0[0x2FA];
    s16 input_lock_timer;
};

typedef struct {
    u8 pad00[0x1D0];
    Moby *members[4];
} Squad;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x450];
} View;

extern s32 D_0021E81C;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 draw_callbacks;
extern Moby *moby_array;
extern Places level_cuboids;
extern View cameras[];
extern s32 current_zone_index[];
extern Hero *hero_pointers[];

extern void camera_end_scripted_mode(s32, s32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_update_bounds(Moby *);
extern Squad *squad_get(void);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Hero *local_hero_get(s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void hero_equip_weapon_slot(Hero *, s32);
extern s32 hero_get_teleport_state_kind(Hero *);
extern void views_set_black(void);
extern void chunk_switch(s32, s32);
extern void moby_side_quad_draw(Moby *);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, vu0_q *);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern s32 view_blend_weights_fade_out(f32);
extern void moby_set_phase(Moby *, s32);
extern void water_start_ripple_patch(s32, s32);
extern s32 sound_voice_is_active(s32, Moby *);
extern void hero_begin_teleport(Hero *, vu0_q *, s32, f32);

/* Whether the mode has just been entered; marks it as seen. */
static __inline__ s32 begin_mode(Moby *moby) {
    if (!(moby->started & 0x20)) {
        moby->started |= 0x20;
        return 1;
    }
    return 0;
}

/* Puts the station three units above a place, turned the other way round. */
static __inline__ void move_to(Moby *moby, Cuboid *place) {
    moby->pos = place->pos;
    moby->pos = vu0_add_z(moby->pos, vu0_lit_x(3.0f));
    *(vu0_q *)moby->turn = place->turn;
    moby->turn[2] = angle_add(moby->turn[2], 4.712389f);
}

/* Shows the station and what is drawn with it. */
static __inline__ void show(Moby *moby) {
    moby->f31 = 1;
    moby->mode_flags &= 0xFFFE;
    moby->collision = 0;
}

/* Puts a hero behind the station, some way from a place. */
static __inline__ void put_behind(Hero *hero, Moby *moby, Cuboid *place, f32 distance) {
    Spot spot;
    f32 turn[4] __attribute__((aligned(16)));

    spot.at = vu0_add_xyz(vu0_neg_xyz(vu0_scale_xyz(moby->ahead, vu0_float_x(distance))), place->pos);
    *(vu0_q *)turn = place->turn;
    hero_teleport(hero, &spot.at, (vu0_q *)turn, 0x71, 1, 1, 0, 1);
    hero_equip_weapon_slot(hero, 1);
}

/* Sends the first hero to a spot, facing the way a place does. */
static __inline__ void send_to(vu0_q *at, Cuboid *place) {
    hero_begin_teleport(local_hero_get(0), at, 0, ((f32 *)&place->turn)[2]);
}

/* A place of the level. */
static __inline__ Cuboid *place_at(s32 index) {
    return &level_cuboids.cuboids[index];
}

/* Puts a hero in the state of a scene. */
static __inline__ void hold_hero(Hero *hero) {
    hero->calls->f3C(hero, 0x71, 1, 0, 1);
}

/* An object of the level. */
static __inline__ Moby *moby_at(s32 index) {
    return &moby_array[index];
}

/* Hides the members of the squad. */
static __inline__ void hide_squad(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Moby *member = squad_get()->members[i];

        if (member != 0) {
            member->f31 = 0;
            member->mode_flags |= 3;
        }
    }
}

/* Ten units in the direction of an angle on the ground plane. */
static __inline__ vu0_q ten_ahead(f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_join(vu0_quad_floats(pair[1] * 10.0f, pair[0] * 10.0f), vu0_pair_const(0, 0));
}

/* The length of a vector on the ground plane. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Fills the angles of a camera. */
static __inline__ void set_angle(f32 *angle, f32 x, f32 y, f32 z, f32 w) {
    angle[0] = x;
    angle[1] = y;
    angle[2] = z;
    angle[3] = w;
}

/* Puts the first camera nine units in front of an object, looking back at it. */
static __inline__ void look_at(Moby *target) {
    f32 look[4] __attribute__((aligned(16)));
    vu0_q at;
    f32 pitch;

    moby_joint_world_position(target, 0, &at);
    camera_scripted_set_position(0, vu0_add_xyz(vu0_scale_xyz(target->ahead, vu0_lit_x(9.0f)), at));
    pitch = -math_atan2(flat_length(vu0_neg_xyz(target->ahead)), vec_z(vu0_neg_xyz(target->ahead)));
    set_angle(look, 0.0f, pitch,
              math_atan2(vec_x(vu0_neg_xyz(target->ahead)), vec_y(vu0_neg_xyz(target->ahead))), 1.0f);
    camera_scripted_set_angles(0, (vu0_q *)look);
}

/* Moves the first camera to a spot, turned the way a place is, in four steps. */
static __inline__ void view_from(vu0_q at, Cuboid *place) {
    f32 turn[4] __attribute__((aligned(16)));

    *(vu0_q *)turn = place->turn;
    camera_scripted_start(0, cameras[0].position, &cameras[0].rotation, 4, 0, 0);
    camera_scripted_set_position(0, at);
    camera_scripted_set_angles(0, (vu0_q *)turn);
}

/* A spot in front of the station's first joint. */
static __inline__ vu0_q front_of(Moby *moby) {
    vu0_q joint[4];

    moby_joint_world_matrix(moby, 1, joint);
    return vu0_add_xyz(vu0_add_z(vu0_scale_xyz(joint[1], vu0_lit_x(1.0f)), vu0_const_x(0x3F800000)), joint[3]);
}

/* Reads the station's first joint, which nothing uses. */
static __inline__ void read_joint(Moby *moby) {
    vu0_q joint[4];

    moby_joint_world_matrix(moby, 1, joint);
}

/* Runs the scene of the station that brings the heroes in or takes them away: moves the station and the heroes to their
 * places and the first camera from one view to the next. Tells whether the station is in one of the two states with a
 * scene. The spot in front of the place is read before it is set, as on the disc: only its w is left. */
s32 mission_station_run_transport_scene(Moby *moby) {
    MissionStationVars *vars;

    if (moby->state != 11 && moby->state != 13) {
        return 0;
    }
    vars = moby->vars;
    if (moby->mode != 7) {
        Hero *hero;
        s32 i;

        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero != 0) {
                hero->input_lock_timer = 2;
                water_start_ripple_patch(i, 2);
            }
        }
    }
    switch (moby->mode) {
    case 0:
        if (begin_mode(moby)) {
            Cuboid *place;
            Hero *hero;
            s32 i;

            views_set_black();
            place = place_at(vars->first_cuboid);
            move_to(moby, place);
            moby_update_bounds(moby);
            show(moby);
            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0) {
                    put_behind(hero, moby, place, i != 0 ? 3.5f : 1.5f);
                }
            }
            hide_squad();
            vars->fA0 = 0;
            vars->fB0 = 0;
        }
        chunk_switch(1, 0);
        if (current_zone_index[0] == 1) {
            moby_set_phase(moby, 1);
        }
        break;
    case 1:
        if (begin_mode(moby)) {
            views_set_black();
            D_0021E81C = 0;
            view_from(front_of(moby), place_at(vars->first_cuboid));
            vars->timer = 40;
        }
        if (view_blend_weights_fade_out(0.01f) && timer_tick(&vars->timer)) {
            vars->timer = 120;
            moby_set_phase(moby, 2);
        }
        break;
    case 2:
        if (!sound_voice_is_active(0, moby)) {
            sound_play_moby(0, 4, moby);
        }
        vars->fC0 = -2.0943952f;
        if (timer_tick(&vars->timer)) {
            sound_stop_by_index(0, moby);
            moby_set_phase(moby, 3);
        }
        break;
    case 3:
        if (begin_mode(moby)) {
            Spot spot;
            Cuboid *place = place_at(vars->first_cuboid);

            spot.at = vu0_set_xyz(spot.at, ten_ahead(((f32 *)&place->turn)[2]));
            spot.at = vu0_add_xyz(spot.at, place->pos);
            send_to(&spot.at, place);
            hero_equip_weapon_slot(local_hero_get(0), 1);
        }
        vars->fC0 = -2.0943952f;
        hero_equip_weapon_slot(local_hero_get(0), 1);
        if (!hero_get_teleport_state_kind(local_hero_get(0))) {
            hold_hero(local_hero_get(0));
            moby_set_phase(moby, 5);
        }
        break;
    case 4:
        if (begin_mode(moby)) {
            Hero *hero;

            if (moby->state == 11) {
                camera_end_scripted_mode(0, 0);
            }
            if (moby->state == 13) {
                Cuboid *place = place_at(vars->first_cuboid);
                vu0_q at;
                s32 i;

                move_to(moby, place);
                show(moby);
                for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                    if (hero != 0) {
                        put_behind(hero, moby, place, i == 0 ? 3.5f : 1.5f);
                    }
                }
                at = vu0_set_xyz(at, ten_ahead(((f32 *)&place->turn)[2]));
                at = vu0_add_xyz(at, place->pos);
                local_hero_get(0)->pos = at;
                local_hero_get(0)->turn = place->turn;
                hide_squad();
                vars->fA0 = 0;
            }
            {
                Cuboid *place = place_at(vars->second_cuboid);

                camera_scripted_start(0, place->pos, &place->turn, 4, 0, 0);
                camera_scripted_set_position(0, place->pos);
                camera_scripted_set_angles(0, &place->turn);
            }
            hold_hero(local_hero_get(0));
            vars->timer = 10;
        }
        hero_equip_weapon_slot(local_hero_get(0), 1);
        if (timer_tick(&vars->timer)) {
            if (moby->state == 11) {
                moby_set_phase(moby, 5);
            } else {
                moby_set_phase(moby, 6);
            }
        }
        break;
    case 5:
        if (begin_mode(moby)) {
            camera_end_scripted_mode(0, 0);
            read_joint(moby);
            camera_scripted_start(0, cameras[0].position, &cameras[0].rotation, 2, 0xF0, 0);
            look_at(moby_at(vars->look_at_index));
            hold_hero(local_hero_get(0));
            vars->timer = 90;
        }
        hero_equip_weapon_slot(local_hero_get(0), 1);
        vars->fC0 = -2.0943952f;
        if (timer_tick(&vars->timer)) {
            if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
                D_0021E81C = 1;
            }
            moby_set_phase(moby, 7);
        }
        break;
    case 6:
        if (begin_mode(moby)) {
            D_0021E81C = 0;
            vars->timer = -1;
            break;
        }
        if (vars->timer == -1) {
            Cuboid *place = &level_cuboids.cuboids[vars->second_cuboid];

            camera_scripted_start(0, place->pos, &place->turn, 2, 0xF0, 0);
            look_at(moby_at(vars->look_at_index));
            vars->timer = 90;
        }
        if (timer_tick(&vars->timer)) {
            if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
                D_0021E81C = 1;
            }
            moby_set_phase(moby, 7);
        }
        break;
    case 7:
        if (begin_mode(moby)) {
            camera_end_scripted_mode(0, 0);
        }
        vars->fC0 = -2.0943952f;
        break;
    }
    callback_list_append(&draw_callbacks, moby_side_quad_draw, moby);
    return 1;
}
