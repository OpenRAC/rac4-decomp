/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Stat {
    u16 count;
    u8 pad2[2];
    u32 last_time;
    u32 level_mask;
} Stat;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 f31;
    u8 pad32[0x67 - 0x32];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    struct Vars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 rotation[3];
    u8 padFC[4];
} Moby;

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_view_index)(Hero *);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[8];
    f32 yaw;
    u8 padBC[0x266D - 0xBC];
    u8 is_local;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
};

typedef struct {
    u8 pad0[0x3BA];
    s16 input_lock_timer;
} Player;

typedef struct {
    u8 pad0[0x2B8];
    Hero *hero;
    u8 pad2BC[0x2E0 - 0x2BC];
    u8 airborne;
    u8 pad2E1[7];
    f32 health;
} Vehicle;

typedef struct Vars {
    u8 pad0[0x50];
    f32 health;
    s32 max_health;
    u8 pad58[0x8B - 0x58];
    u8 f8B;
    u8 pad8C[0x170 - 0x8C];
    Vehicle *vehicle;
    u8 pad174[0x180 - 0x174];
    vu0_q seat_position;
    vu0_q view_position;
    f32 camera_angles[4];
    u8 pad1B0[0x1CD - 0x1B0];
    u8 camera_index;
    u8 f1CE;
    u8 sounds_stopped;
    u8 pad1D0[4];
    f32 f1D4;
    u8 pad1D8[0x1F8 - 0x1D8];
    f32 mount_progress;
    u8 pad1FC[6];
    u8 hit_hazard;
    u8 f203;
    s16 first_sound;
    s16 second_sound;
    s16 third_sound;
    u8 pad20A[6];
    u8 f210;
    u8 pad211[3];
    f32 mount_yaw;
} Vars;

extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern void overlay_open_with_callback(s32, s32, void *);
extern void message_request_once_pal(s32, s32, s32);
extern const char *text_get(s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void moby_delete_pal(void *);
extern f32 moby_compute_anim_time(Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void sound_stop_handle(s16);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 func_L00_005A1078(void);
extern void func_L01_005DBEC8(s32, const char *, s32);
extern s32 func_L01_005DC178(s32);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, f32 *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern s32 vehicle_assign_seats(Moby *, s32, s32);
extern void func_L04_004C72A0(void);
extern s32 hoverbike_setup(Moby *, Vars *);
extern void hoverbike_seat_rider(Moby *);
extern void hoverbike_start_ride(Moby *, Vars *);
extern void hoverbike_update_sounds(Moby *, Vars *);
extern void hoverbike_start_first_drive(Moby *);
extern void winged_vehicle_draw_jets(Moby *);
extern u8 D_00171DBD[];
extern Stat message_records[];
extern u32 play_time_frames;
extern s32 game_state;
extern s32 current_level;
extern s32 D_0021EE54;
extern s32 D_0021F224;
extern vu0_q hoverbike_seat_offset[];
extern vu0_q D_L02_00222170[];
extern vu0_q D_L02_00222190[];
extern vu0_q D_L02_002221B0[];
extern s32 D_00222B9C;
extern Player *hero_list_pal[];

/* Seat points and turns of the two players, and the tilt of the view. */
vu0_q *hoverbike_seat_offset_ptr[1] = { hoverbike_seat_offset };
vu0_q *D_L02_00222180[1] = { D_L02_00222170 };
vu0_q *D_L02_002221A0[1] = { D_L02_00222190 };
f32 D_L02_002221A4 = -1.5707964f;
f32 D_L02_002221A8 = 1.5707964f;
vu0_q *D_L02_002221C0[1] = { D_L02_002221B0 };
f32 D_L02_002221C4[1] = { 0.0f };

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

/* Counts an event. */
static __inline__ void stat_count(Stat *stat) {
    if (stat->count < 0xFFFF) {
        stat->count++;
    }
}

/* Keeps the latest time of an event. */
static __inline__ void stat_time(Stat *stat, u32 time) {
    if (stat->last_time < time) {
        stat->last_time = time;
    }
}

/* Counts an event and marks its time and the planet. */
static __inline__ void stat_mark(Stat *stat) {
    stat_count(stat);
    stat_time(stat, play_time_frames);
    stat->level_mask = stat->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Update of a hoverbike: sets it up, places the seats, brings the rider onto the seat, warns of
   low health, records the first ride and queues its shadow, drawing and sounds. */
void hoverbike_update(Moby *moby) {
    Vars *vars = moby->pvars;
    s32 update_sounds = 1;
    f32 value;
    Vehicle *vehicle;

    if (moby->state == 0) {
        if (!hoverbike_setup(moby, vars)) {
            return;
        }
        update_sounds = 0;
    }
    if (moby->state == 1) {
        if (!vehicle_assign_seats(moby, vars->f210 == 0xFF, vars->f210 == 2)) {
            return;
        }
        hoverbike_start_ride(moby, vars);
        if (D_0021F224) {
            hoverbike_start_first_drive(moby);
        } else {
            Hero *hero = vars->vehicle->hero;
            vu0_q offset;
            f32 turn;

            if (hero->methods->get_view_index(hero) == 0) {
                offset = vu0_turn(*D_L02_00222180[0], moby->basis);
                turn = D_L02_002221A4;
            } else {
                offset = vu0_turn(*D_L02_002221A0[0], moby->basis);
                turn = D_L02_002221A8;
            }
            vars->seat_position = vu0_add_xyz(moby->position, offset);
            vars->mount_yaw = angle_add_pal(moby->rotation[2], turn);
            offset = vu0_scale_xyz(offset, vu0_const_x(0x3F000000));
            vars->view_position = vu0_add_xyz(offset, vu0_turn(*D_L02_002221C0[0], moby->basis));
            vars->camera_angles[0] = 0.0f;
            vars->camera_angles[1] = 0.2617994f;
            vars->camera_angles[2] = angle_add_pal(moby->rotation[2], turn * D_L02_002221C4[0]);
            camera_scripted_set_position(vars->camera_index, vu0_add_xyz(vars->view_position, moby->position));
            camera_scripted_set_angles(vars->camera_index, vars->camera_angles);
        }
    }
    if (vars->f8B == 1) {
        if (D_0021EE54 == 1) {
            moby->f67 = 8;
            vars->f8B = 0;
        } else {
            moby_delete_pal(moby);
        }
        return;
    }
    vehicle = vars->vehicle;
    if (vehicle != NULL) {
        Hero *hero;

        value = vehicle->health;
        vars->health = value;
        hero = vehicle->hero;
        if (hero != NULL && value < (f32)(vars->max_health / 2)) {
            if (D_0021EE54 != 1) {
                message_request_once_pal(0x2FA0, 0x675, 2);
            } else if (D_00171DBD[0] && value > 0.0f && hero->is_local &&
                       (func_L01_005DC178(hero->methods->get_view_index(hero)) & 0x20) && message_records[2015].count == 0) {
                func_L01_005DBEC8(hero->methods->get_view_index(hero), text_get(0x339B), 150);
                stat_count(&message_records[2015]);
            }
        }
    }
    if (moby->f67 == 10) {
        if (vars->sounds_stopped == 0) {
            sound_play_moby_pal(7, 0, moby);
            sound_stop_handle(vars->third_sound);
            sound_stop_handle(vars->second_sound);
            sound_stop_handle(vars->first_sound);
            vars->sounds_stopped = 1;
        }
        return;
    }
    if (D_0021EE54 != 1 && !func_L00_005A1078() && game_state != 2 && moby->state == 4 && vars->vehicle != NULL &&
        vars->vehicle->hero != NULL && message_records[1782].count == 0) {
        if (message_records[1782].last_time == 0) {
            if (message_records[1782].last_time < play_time_frames) {
                message_records[1782].last_time = play_time_frames;
            }
        } else if (play_time_frames - message_records[1782].last_time > 50) {
            s32 i;
            Player *player;

            if (message_records[1782].last_time < play_time_frames) {
                message_records[1782].last_time = play_time_frames;
            }
            overlay_open_with_callback(0x326E, 6, func_L04_004C72A0);
            stat_mark(&message_records[1782]);
            for (i = 0, player = hero_list_pal[0]; i < 10; player = hero_list_pal[++i]) {
                if (player != NULL) {
                    player->input_lock_timer = 25;
                }
            }
        }
    }
    if (vehicle->hero != NULL) {
        if (moby->state == 3) {
            if (moby_compute_anim_time(vehicle->hero->moby) > 7.0f) {
                f32 part = vars->mount_progress;
                f32 height;
                Hero *hero;

                if (part < 0.5f) {
                    height = 1.0f - part * 2.0f;
                } else {
                    height = (part - 0.5f) * 2.0f;
                }
                value = 1.0f - height * height;
                hero = vehicle->hero;
                hero->position = vector_lerp(
                    vars->seat_position,
                    vu0_add_z(vu0_turn_point(*hoverbike_seat_offset_ptr[0], moby->basis, moby->position), vu0_float_x(value * 2.5f)),
                    vars->mount_progress);
                vehicle->hero->moby->position = vehicle->hero->position;
                vehicle->hero->yaw = angle_add_pal(moby->rotation[2], angle_sub_pal(vars->mount_yaw, moby->rotation[2]) * (1.0f - vars->mount_progress));
                vehicle->hero->moby->rotation[2] = vehicle->hero->yaw;
                euler_basis(vehicle->hero->moby, vehicle->hero->moby->rotation);
            } else {
                vehicle->hero->position = vars->seat_position;
                vehicle->hero->moby->position = vehicle->hero->position;
                vehicle->hero->yaw = vars->mount_yaw;
                vehicle->hero->moby->rotation[2] = vehicle->hero->yaw;
                euler_basis(vehicle->hero->moby, vehicle->hero->moby->rotation);
            }
        } else {
            hoverbike_seat_rider(moby);
        }
    }
    if (vehicle->health <= 0.0f) {
        return;
    }
    if (vars->hit_hazard == 0) {
        if (vehicle->airborne) {
            moby_set_far_drawing(moby, 24.0f, -1.0f, 1.5f);
        } else {
            vu0_q from = vu0_add_xyz(moby->position, vu0_scale_xyz(moby->basis[2], vu0_const_x(0x3E800000)));
            vu0_q to = vu0_sub_xyz(from, vu0_scale_xyz(moby->basis[2], vu0_const_x(0x40000000)));

            moby_set_far_drawing(moby, 24.0f, vec_z(vector_lerp(from, to, vars->f1D4)), 1.5f);
        }
    }
    if ((u32)(moby->state - 3) < 2 && moby->f31 && vehicle->health > 0.0f) {
        callback_list_append_pal(&D_00222B9C, winged_vehicle_draw_jets, moby);
    }
    if (update_sounds) {
        hoverbike_update_sounds(moby, vars);
    }
}
