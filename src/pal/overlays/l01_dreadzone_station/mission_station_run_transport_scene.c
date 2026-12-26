/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    s32 first_cuboid;
    s32 second_cuboid;
    s32 look_at_index;
    u8 pad14[0x1C - 0x14];
    s32 timer;
    u8 pad20[0xA0 - 0x20];
    s32 unkA0;
    u8 padA4[0xB0 - 0xA4];
    s32 unkB0;
    u8 padB4[0xC0 - 0xB4];
    f32 turn;
} MissionStationVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 visible;
    u8 pad32[2];
    u16 mode;
    u8 pad36[0x67 - 0x36];
    u8 step;
    u8 pad68[0x98 - 0x68];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    MissionStationVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 flags;
    u8 padBF;
    vu0_q axes[3];
    f32 rot[4];
} Moby;

typedef struct {
    u8 pad00[0x30];
    vu0_q pos;
    u8 pad40[0x70 - 0x40];
    f32 rot[4];
} Spot;

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    s32 (*change)(Hero *, s32, s32, s32, s32);
} HeroTable;

struct Hero {
    u8 pad000[0x14];
    HeroTable *table;
    u8 pad018[0xA0 - 0x18];
    vu0_q pos;
    vu0_q rot;
    u8 pad0C0[0x3BA - 0xC0];
    s16 input_lock_timer;
};

typedef struct {
    vu0_q pos;
    vu0_q rot;
    u8 pad20[0x470 - 0x20];
} Camera;

typedef struct {
    u8 pad000[0x1D0];
    Moby *mobys[4];
} Hud;

extern Hero *hero_pointers[];
extern Spot *level_cuboids;
extern s32 current_zone_index[];
extern s32 D_0021E89C;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern Camera cameras[];
extern Moby *moby_array;
extern s32 draw_callbacks;

extern void water_start_ripple_patch(s32, s32);
extern void views_set_black(void);
extern f32 angle_add_pal(f32, f32);
extern void moby_update_bounds(Moby *);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void hero_equip_weapon_slot(Hero *, s32);
extern Hud *squad_get_pal(void);
extern void chunk_switch(s32, s32);
extern void moby_set_phase(Moby *, s32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, vu0_q *);
extern s32 view_blend_weights_fade_out(f32);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_voice_is_active(s32, Moby *);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern void sound_stop_by_index(s32, Moby *);
extern Hero *local_hero_get_pal(s32);
extern void hero_begin_teleport(Hero *, vu0_q *, s32, f32);
extern s32 hero_get_teleport_state_kind(Hero *);
extern void camera_end_scripted_mode(s32, s32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 math_atan2_pal(f32, f32);
extern void callback_list_append_pal(void *, void (*)(void), Moby *);
extern void moby_side_quad_draw(void);

/* True the first time it is asked in a step. */
static __inline__ s32 entered(Moby *moby) {
    if (!(moby->flags & 0x20)) {
        moby->flags |= 0x20;
        return 1;
    }
    return 0;
}

/* The vector (cos, sin, 0) of an angle times a length. */
static __inline__ vu0_q ahead(f32 angle, f32 length) {
    f32 pair[2];
    f32 s, c;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    s = pair[0];
    c = pair[1];
    return vu0_join(vu0_quad_floats(c * length, s * length), vu0_pair_const(0, 0));
}

/* The length of a vector on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_mul(v, v)), saved);

    saved[1] = root;
    return vu0_read_x(saved[1]);
}

/* Points the camera from a place in front of an object back at it. */
static __inline__ void look_back(Moby *moby) {
    f32 rot[4];
    f32 pitch = -math_atan2_pal(flat_length(vu0_neg_xyz(moby->axes[0])), vec_z(vu0_neg_xyz(moby->axes[0])));
    f32 yaw = math_atan2_pal(vec_x(vu0_neg_xyz(moby->axes[0])), vec_y(vu0_neg_xyz(moby->axes[0])));

    rot[0] = 0.0f;
    rot[1] = pitch;
    rot[2] = yaw;
    rot[3] = 1.0f;
    camera_scripted_set_angles(0, (vu0_q *)rot);
}

/* A place in front of and above the object's bone. */
static __inline__ vu0_q door_place(Moby *moby) {
    vu0_q frame[4];

    moby_joint_world_matrix_pal(moby, 1, frame);
    return vu0_add_xyz(vu0_add_z(vu0_scale_xyz(frame[1], vu0_const_x(0x3F800000)), vu0_lit_x(1.0f)), frame[3]);
}

/* Sets the camera to a place and a turn. */
static __inline__ void place_camera(vu0_q at, vu0_q turn) {
    f32 rot[4];

    *(vu0_q *)rot = turn;
    camera_scripted_start(0, cameras[0].pos, &cameras[0].rot, 4, 0, 0);
    camera_scripted_set_position(0, at);
    camera_scripted_set_angles(0, (vu0_q *)rot);
}

/* Makes a hero change to a state. */
static __inline__ void hero_change(Hero *hero, s32 state) {
    hero->table->change(hero, state, 1, 0, 1);
}

/* Sets x, y and z of a place to a vector ahead. */
static __inline__ void set_ahead(vu0_q *out, f32 angle, f32 length) {
    *out = vu0_set_xyz(*out, ahead(angle, length));
}

/* Runs the scene in which the heroes leave through a door, step by step. */
s32 mission_station_run_transport_scene(Moby *moby) {
    MissionStationVars *vars;

    if (moby->state != 0xB && moby->state != 0xD) {
        return 0;
    }
    vars = moby->vars;
    if (moby->step != 7) {
        Hero *hero;
        s32 i;

        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero != 0) {
                hero->input_lock_timer = 2;
                water_start_ripple_patch(i, 2);
            }
        }
    }
    switch (moby->step) {
    case 0:
        if (entered(moby)) {
            Spot *spot;
            Hero *hero;
            s32 i, n;

            views_set_black();
            spot = &level_cuboids[vars->first_cuboid];
            moby->pos = spot->pos;
            moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x40400000));
            *(vu0_q *)moby->rot = *(vu0_q *)spot->rot;
            moby->rot[2] = angle_add_pal(moby->rot[2], 4.712389f);
            moby_update_bounds(moby);
            moby->visible = 1;
            moby->collision = 0;
            moby->mode &= ~1;
            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0) {
                    vu0_q at;
                    f32 rot[4];
                    f32 back = 1.5f;

                    if (i != 0) {
                        back = 3.5f;
                    }
                    at = vu0_add_xyz(vu0_neg_xyz(vu0_scale_xyz(moby->axes[0], vu0_float_x(back))), spot->pos);
                    *(vu0_q *)rot = *(vu0_q *)spot->rot;
                    hero_teleport(hero, &at, (vu0_q *)rot, 0x71, 1, 1, 0, 1);
                    hero_equip_weapon_slot(hero, 1);
                }
            }
            for (n = 0; n < 4; n++) {
                Moby *part = squad_get_pal()->mobys[n];

                if (part != 0) {
                    part->visible = 0;
                    part->mode |= 3;
                }
            }
            vars->unkA0 = 0;
            vars->unkB0 = 0;
        }
        chunk_switch(1, 0);
        if (current_zone_index[0] == 1) {
            moby_set_phase(moby, 1);
        }
        break;
    case 1:
        if (entered(moby)) {
            Spot *spot;
            vu0_q at;

            views_set_black();
            D_0021E89C = 0;
            at = door_place(moby);
            spot = &level_cuboids[vars->first_cuboid];
            place_camera(at, *(vu0_q *)spot->rot);
            vars->timer = 0x21;
        }
        if (view_blend_weights_fade_out(0.012f) && timer_tick_pal(&vars->timer)) {
            vars->timer = 0x64;
            moby_set_phase(moby, 2);
        }
        break;
    case 2:
        if (!sound_voice_is_active(0, moby)) {
            sound_play_moby_pal(0, 4, moby);
        }
        vars->turn = -2.0943952f;
        if (timer_tick_pal(&vars->timer)) {
            sound_stop_by_index(0, moby);
            moby_set_phase(moby, 3);
        }
        break;
    case 3:
        if (entered(moby)) {
            Spot *spot = &level_cuboids[vars->first_cuboid];
            vu0_q at;

            set_ahead(&at, spot->rot[2], 10.0f);
            at = vu0_add_xyz(at, spot->pos);
            hero_begin_teleport(local_hero_get_pal(0), &at, 0, spot->rot[2]);
            hero_equip_weapon_slot(local_hero_get_pal(0), 1);
        }
        vars->turn = -2.0943952f;
        hero_equip_weapon_slot(local_hero_get_pal(0), 1);
        if (!hero_get_teleport_state_kind(local_hero_get_pal(0))) {
            hero_change(local_hero_get_pal(0), 0x71);
            moby_set_phase(moby, 5);
        }
        break;
    case 4:
        if (entered(moby)) {
            if (moby->state == 0xB) {
                camera_end_scripted_mode(0, 0);
            }
            if (moby->state == 0xD) {
                Spot *spot;
                vu0_q goal;
                Hero *hero;
                s32 i, n;

                spot = &level_cuboids[vars->first_cuboid];
                moby->pos = spot->pos;
                moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x40400000));
                *(vu0_q *)moby->rot = *(vu0_q *)spot->rot;
                moby->rot[2] = angle_add_pal(moby->rot[2], 4.712389f);
                moby->visible = 1;
                moby->collision = 0;
                moby->mode &= ~1;
                for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                    if (hero != 0) {
                        vu0_q at;
                        f32 rot[4];
                        f32 back = 1.5f;

                        if (i == 0) {
                            back = 3.5f;
                        }
                        at = vu0_add_xyz(vu0_neg_xyz(vu0_scale_xyz(moby->axes[0], vu0_float_x(back))), spot->pos);
                        *(vu0_q *)rot = *(vu0_q *)spot->rot;
                        hero_teleport(hero, &at, (vu0_q *)rot, 0x71, 1, 1, 0, 1);
                        hero_equip_weapon_slot(hero, 1);
                    }
                }
                set_ahead(&goal, spot->rot[2], 10.0f);
                goal = vu0_add_xyz(goal, spot->pos);
                local_hero_get_pal(0)->pos = goal;
                local_hero_get_pal(0)->rot = *(vu0_q *)spot->rot;
                for (n = 0; n < 4; n++) {
                    Moby *part = squad_get_pal()->mobys[n];

                    if (part != 0) {
                        part->visible = 0;
                        part->mode |= 3;
                    }
                }
                vars->unkA0 = 0;
            }
            {
                Spot *exit = &level_cuboids[vars->second_cuboid];

                camera_scripted_start(0, exit->pos, (vu0_q *)exit->rot, 4, 0, 0);
                camera_scripted_set_position(0, exit->pos);
                camera_scripted_set_angles(0, (vu0_q *)exit->rot);
            }
            hero_change(local_hero_get_pal(0), 0x71);
            vars->timer = 8;
        }
        hero_equip_weapon_slot(local_hero_get_pal(0), 1);
        if (timer_tick_pal(&vars->timer)) {
            if (moby->state == 0xB) {
                moby_set_phase(moby, 5);
            } else {
                moby_set_phase(moby, 6);
            }
        }
        break;
    case 5:
        if (entered(moby)) {
            vu0_q at;
            Moby *partner;

            camera_end_scripted_mode(0, 0);
            door_place(moby);
            camera_scripted_start(0, cameras[0].pos, &cameras[0].rot, 2, 0xF0, 0);
            partner = &moby_array[vars->look_at_index];
            moby_joint_world_position_pal(partner, 0, &at);
            camera_scripted_set_position(0, vu0_add_xyz(vu0_scale_xyz(partner->axes[0], vu0_const_x(0x41100000)), at));
            look_back(partner);
            hero_change(local_hero_get_pal(0), 0x71);
            vars->timer = 0x4B;
        }
        hero_equip_weapon_slot(local_hero_get_pal(0), 1);
        vars->turn = -2.0943952f;
        if (timer_tick_pal(&vars->timer)) {
            if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
                D_0021E89C = 1;
            }
            moby_set_phase(moby, 7);
        }
        break;
    case 6:
        if (entered(moby)) {
            D_0021E89C = 0;
            vars->timer = -1;
            break;
        }
        if (vars->timer == -1) {
            vu0_q at;
            Moby *partner;
            Spot *spot = &level_cuboids[vars->second_cuboid];

            camera_scripted_start(0, spot->pos, (vu0_q *)spot->rot, 2, 0xF0, 0);
            partner = &moby_array[vars->look_at_index];
            moby_joint_world_position_pal(partner, 0, &at);
            camera_scripted_set_position(0, vu0_add_xyz(vu0_scale_xyz(partner->axes[0], vu0_const_x(0x41100000)), at));
            look_back(partner);
            vars->timer = 0x4B;
        }
        if (timer_tick_pal(&vars->timer)) {
            if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
                D_0021E89C = 1;
            }
            moby_set_phase(moby, 7);
        }
        break;
    case 7:
        if (entered(moby)) {
            camera_end_scripted_mode(0, 0);
        }
        vars->turn = -2.0943952f;
        break;
    }
    callback_list_append_pal(&draw_callbacks, moby_side_quad_draw, moby);
    return 1;
}
