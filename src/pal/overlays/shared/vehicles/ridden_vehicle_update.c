/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(void *);
} Vt;

typedef struct {
    u8 pad00[0x14];
    Vt *vt;
    u8 pad18[0xB4 - 0x18];
    f32 fB4;
    f32 fB8;
    u8 padBC[0x266D - 0xBC];
    u8 f266D;
    u8 pad266E[0x2F04 - 0x266E];
    f32 f2F04;
    f32 f2F08;
    f32 f2F0C;
} Hero;

typedef union {
    vu0_q q;
    struct {
        f32 x, y, z, w;
    } v;
} Point;

typedef struct {
    u8 pad000[0x1F0];
    Point f1F0;
    u8 pad200[4];
    f32 f204;
    f32 f208;
    u8 pad20C[0x2B8 - 0x20C];
    Hero *driver;
    Hero *passenger;
    u8 pad2C0[0xC];
    s32 f2CC;
    u8 pad2D0[8];
    s32 f2D8;
    u8 pad2DC[0xC];
    f32 f2E8;
} Vehicle;

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x50];
    f32 f50;
    s32 f54;
    u8 pad058[0x8B - 0x58];
    u8 f8B;
    u8 pad08C[0x97 - 0x8C];
    u8 f97;
    u8 pad098[0x1C0 - 0x98];
    f32 f1C0;
    u8 pad1C4[0x1C];
    f32 f1E0;
    u8 pad1E4[0x2E0 - 0x1E4];
    Vehicle *vehicle;
    u8 pad2E4[0xE];
    s16 f2F2;
    Moby *f2F4;
    f32 f2F8;
    f32 f2FC;
    u8 pad300[0x20];
    s32 f320;
    f32 f324;
    f32 f328;
    u8 pad32C[0x20];
    u8 f34C;
    u8 f34D;
    u8 pad34E[2];
    s16 f350;
    s16 f352;
    u8 f354;
    u8 pad355;
    s16 f356;
    Moby *f358;
    u8 pad35C[0x3F8 - 0x35C];
    f32 f3F8;
} RiddenVehicleVars;


struct Moby {
    u8 pad00[0x10];
    Point position;
    u8 state;
    u8 pad21[0x13];
    u16 mode_flags;
    u8 pad36[2];
    u64 light_word;
    u8 pad40[0x27];
    u8 f67;
    u8 pad68[2];
    u16 state_frames;
    u8 pad6C[0x3C];
    void (*update_function)(Moby *);
    RiddenVehicleVars *vars;
};

typedef struct {
    u8 pad00[0x19];
    u8 f19;
} Voice;

typedef struct {
    u8 pad00[4];
    Voice *f4;
    u8 pad08[8];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

typedef struct {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

extern s32 timer_tick_byte(void *);
extern Sound *sound_from_handle(s16);
extern void overlay_open_with_callback(s32, s32, void (*)(void));
extern s32 message_request_pal(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 message_request_once_pal(s16, s16, s32);
extern s32 text_get(s32);
extern void moby_delete_pal(void *);
extern void func_00474368(void *, s32, s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 func_L00_005A1078(void);
extern void func_L01_005DBEC8(s32, s32, s32);
extern s32 func_L01_005DC178(s32);
extern void func_L41_00479BF8(void);
extern void ridden_vehicle_init(Moby *, RiddenVehicleVars *);
extern s32 ridden_vehicle_pre_update(Moby *, RiddenVehicleVars *);
extern void ridden_vehicle_orient(Moby *, RiddenVehicleVars *);
extern void ridden_vehicle_release_attached(void *, s32);
extern s32 walker_has_driver(Moby *, RiddenVehicleVars *);
extern s32 ridden_vehicle_start_passenger_shot(Moby *, RiddenVehicleVars *);
extern void ridden_vehicle_start_driver_camera(Moby *, RiddenVehicleVars *);
extern void ridden_vehicle_end_driver_camera(Moby *, RiddenVehicleVars *);
extern void walker_driver_camera_update(Moby *, RiddenVehicleVars *);
extern s32 walker_read_aim_input(Moby *, RiddenVehicleVars *);
extern s32 walker_has_gunner(Moby *, RiddenVehicleVars *);
extern void ridden_vehicle_start_gunner_camera(Moby *, RiddenVehicleVars *);
extern void ridden_vehicle_carry_hero(Moby *, RiddenVehicleVars *);
extern void walker_update_joint_lean(Moby *, RiddenVehicleVars *, s32);
extern void walker_update_rocket_barrels(Moby *, RiddenVehicleVars *, s32);
extern void walker_reset(Moby *);
extern s32 walker_legs_is_moving(Moby *);
extern s32 walker_legs_is_at_rest(Moby *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern s32 vehicle_assign_seats(void *, s32, s32);

extern u8 D_00171DBD[];
extern Stat message_records[];
extern u32 play_time_frames;
extern s32 game_state;
extern s32 current_level;
extern s32 D_0021EE4C;
extern s32 multiplayer_match_mode, D_0021EE58;
extern s32 ridden_vehicle_hint_shown;
extern u8 *hero_pointers_pal[];

static inline void stat_add(s32 id) {
    Stat *s = &message_records[id];

    if (s->count < 0xFFFF) {
        s->count++;
    }
    if (play_time_frames > s->time) {
        s->time = play_time_frames;
    }
    s->mask = s->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

static inline s32 isPlaying(s16 id, Moby *moby) {
    s32 playing = 0;
    Sound *sound = sound_from_handle(id);

    if (sound != 0 && moby == sound->f1C) {
        playing = sound->f10 != 0;
    }
    return playing;
}

#define STOP_SOUND(id)                                                \
    {                                                                 \
        Sound *sound = func_004546C8(id);                             \
        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {    \
            func_004E2A48(id);                                        \
            id = -1;                                                  \
        }                                                             \
    }

/* Per-frame update of the vehicle: hints, its state, the riders' places and its sounds. */
void ridden_vehicle_update(Moby *moby) {
    RiddenVehicleVars *vars = moby->vars;
    Vehicle *ride;
    Hero *actor;
    s32 hits = 0;
    f32 heading;
    s32 i;
    u8 *hero;
    s32 turning;

    if (func_L00_005A1078() == 0 && game_state != 2 && D_0021EE4C == -1 && multiplayer_match_mode != 1 && vars->vehicle != 0
        && vars->vehicle->driver != 0) {
        if (message_records[0x284].count == 0) {
            if (message_records[0x284].time == 0) {
                if (message_records[0x284].time < play_time_frames) {
                    message_records[0x284].time = play_time_frames;
                }
            } else if (play_time_frames - message_records[0x284].time >= 0x1A) {
                if (message_records[0x284].time < play_time_frames) {
                    message_records[0x284].time = play_time_frames;
                }
                ridden_vehicle_hint_shown = 1;
                if (multiplayer_match_mode == 0 && D_0021EE58 == 1) {
                    overlay_open_with_callback(0x326D, 2, func_L41_00479BF8);
                } else {
                    overlay_open_with_callback(0x326C, 2, func_L41_00479BF8);
                }
                stat_add(0x284);
                hero = hero_pointers_pal[0];
                for (i = 0; i < 10;) {
                    if (hero != 0) {
                        *(s16 *)(hero + 0x3BA) = 0x19;
                    }
                    i++;
                    hero = hero_pointers_pal[i];
                }
            }
        }
    }
    if (!(multiplayer_match_mode == 0 && D_0021EE58 == 1) && multiplayer_match_mode != 1 && vars->vehicle != 0 && vars->vehicle->driver != 0) {
        if (message_records[0x288].count == 0) {
            stat_add(0x288);
        }
        if (message_records[0x288].count < 3 && play_time_frames - message_records[0x288].time >= 0x3E9) {
            message_request_pal(0x2911, 0x288, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            message_records[0x288].count = 0;
        }
    } else if (multiplayer_match_mode == 0 && D_0021EE58 == 1 && vars->vehicle != 0 && vars->vehicle->driver != 0) {
        if (message_records[0x6ED].count == 0) {
            stat_add(0x6ED);
        }
        if (message_records[0x6ED].count < 3 && play_time_frames - message_records[0x6ED].time >= 0x3E9) {
            message_request_pal(0x3130, 0x6ED, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            message_records[0x6ED].count = 0;
        }
    }
    if (moby->state == 0) {
        ridden_vehicle_init(moby, vars);
        return;
    }
    if (moby->state == 7) {
        if (vehicle_assign_seats(moby, vars->f354 == 0xFF, 0) == 0) {
            return;
        }
        func_00474368(moby, 2, -1);
    }
    if (vars->f8B == 1) {
        ridden_vehicle_release_attached(moby, 0);
        if (multiplayer_match_mode == 1) {
            moby->f67 = 8;
            vars->f8B = 0;
        } else {
            moby_delete_pal(moby);
        }
        return;
    }
    ride = vars->vehicle;
    if (ride != 0) {
        vars->f50 = ride->f2E8;
    }
    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        ridden_vehicle_release_attached(moby, 0);
        moby->mode_flags |= 2;
        return;
    }
    if (moby->f67 == 9 && vars->f34C == 0) {
        sound_play_moby_pal(4, 0, moby);
        vars->f34C = 1;
    }
    if (ride != 0 && (actor = ride->driver) != 0 && vars->f50 < (f32)(vars->f54 / 2)) {
        if (multiplayer_match_mode != 1) {
            message_request_once_pal(0x2FA0, 0x675, 2);
            if (current_level == 6) {
                message_request_once_pal(0x290D, 0x285, 2);
            }
        } else if (D_00171DBD[0] != 0 && vars->f50 > 0.0f && actor->f266D != 0) {
            if (func_L01_005DC178(actor->vt->f4C(actor)) & 0x20) {
                if (message_records[0x7DF].count == 0) {
                    func_L01_005DBEC8(actor->vt->f4C(actor), text_get(0x339B), 0x96);
                    if (message_records[0x7DF].count < 0xFFFF) {
                        message_records[0x7DF].count++;
                    }
                }
            }
        }
    }
    if (moby->f67 == 0xA) {
        ridden_vehicle_release_attached(moby, 1);
        if (vars->f34D != 0) {
            return;
        }
        if (vars->f358 != 0) {
            vars->f358->light_word = moby->light_word;
            vars->f358->state = 2;
            vars->f358->mode_flags &= 0xFFFD;
        }
        STOP_SOUND(vars->f350);
        STOP_SOUND(vars->f352);
        sound_stop_moby_voices(moby, 0);
        sound_play_moby_pal(5, 0, moby);
        vars->f34D = 1;
        return;
    }
    if (moby->f67 != 9 && ride->f2E8 <= 0.0f) {
        vars->f97 = 1;
        return;
    }
    if (vars->f320 != 0) {
        ride->f2CC = 0;
    }
    if (ridden_vehicle_pre_update(moby, vars) == 0) {
        return;
    }
    if (moby->f67 == 7 || moby->f67 == 8) {
        return;
    }
    heading = vars->f2F8;
    switch (moby->state) {
    case 1:
        walker_reset(moby);
        if (vars->f354 != 0) {
            func_00474368(moby, 7, -1);
            break;
        }
    case 2:
        if (walker_has_driver(moby, vars) != 0) {
            ridden_vehicle_start_driver_camera(moby, vars);
        }
        ridden_vehicle_start_gunner_camera(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            ridden_vehicle_carry_hero(moby, vars);
            hits = walker_read_aim_input(moby, vars);
            walker_update_rocket_barrels(moby, vars, hits);
        }
        break;
    case 3:
        if (ridden_vehicle_start_passenger_shot(moby, vars) != 0) {
            ridden_vehicle_end_driver_camera(moby, vars);
        } else if (timer_tick_byte(&vars->f2F2) != 0) {
            func_00474368(moby, 6, -1);
        }
        ridden_vehicle_start_gunner_camera(moby, vars);
        ridden_vehicle_orient(moby, vars);
        walker_driver_camera_update(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            ridden_vehicle_carry_hero(moby, vars);
        }
        break;
    case 4:
        if (walker_has_driver(moby, vars) != 0) {
            ridden_vehicle_start_driver_camera(moby, vars);
        } else if (vars->f2F4 == 0 || walker_legs_is_moving(vars->f2F4) == 0) {
            func_00474368(moby, 5, -1);
        }
        ridden_vehicle_start_gunner_camera(moby, vars);
        ridden_vehicle_orient(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            ridden_vehicle_carry_hero(moby, vars);
            hits = walker_read_aim_input(moby, vars);
            walker_update_rocket_barrels(moby, vars, hits);
        }
        break;
    case 5:
        if (walker_has_driver(moby, vars) != 0) {
            ridden_vehicle_start_driver_camera(moby, vars);
        } else if (vars->f2F4 == 0 || walker_legs_is_at_rest(vars->f2F4) != 0) {
            func_00474368(moby, 2, -1);
        } else if (moby->state_frames < 0xFFF8) {
            moby->state_frames++;
        }
        ridden_vehicle_start_gunner_camera(moby, vars);
        ridden_vehicle_orient(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            ridden_vehicle_carry_hero(moby, vars);
            hits = walker_read_aim_input(moby, vars);
            walker_update_rocket_barrels(moby, vars, hits);
        }
        break;
    case 6:
        if (ridden_vehicle_start_passenger_shot(moby, vars) != 0) {
            ridden_vehicle_end_driver_camera(moby, vars);
            hits = 0;
        } else {
            hits = walker_read_aim_input(moby, vars);
        }
        ridden_vehicle_start_gunner_camera(moby, vars);
        ridden_vehicle_orient(moby, vars);
        walker_update_joint_lean(moby, vars, hits);
        walker_update_rocket_barrels(moby, vars, hits);
        walker_driver_camera_update(moby, vars);
        if (walker_has_gunner(moby, vars) != 0) {
            ridden_vehicle_carry_hero(moby, vars);
        }
        break;
    }
    if (ride->f2D8 & 4) {
        if (ride->driver != 0 && ride->driver->f266D != 0) {
            ride->driver->f2F04 = vu0_lane_x(moby->position.q);
            ride->driver->f2F08 = vu0_lane_y(moby->position.q);
            ride->driver->f2F0C = vu0_lane_z(moby->position.q);
            ride->driver->fB4 = vars->f1E0;
            ride->driver->fB8 = vars->f1C0;
        }
        if (ride->passenger != 0 && ride->passenger->f266D != 0) {
            ride->passenger->f2F04 = vu0_lane_x(moby->position.q);
            ride->passenger->f2F08 = vu0_lane_y(moby->position.q);
            ride->passenger->f2F0C = vu0_lane_z(moby->position.q);
            ride->passenger->fB4 = vars->f328;
            ride->passenger->fB8 = vars->f324;
        }
        ride->f1F0 = vars->f2F4 != 0 ? vars->f2F4->position : moby->position;
        if (ride->driver != 0) {
            ride->f204 = vars->f1E0;
            ride->f208 = vars->f1C0;
        } else {
            ride->f204 = vars->f2FC;
            ride->f208 = vars->f2F8;
        }
    }
    turning = heading != vars->f2F8 || (vars->f2F4 != 0 && vars->f2F4->vars->f3F8 != 0.0f);
    if (turning) {
        if (!isPlaying(vars->f350, moby)) {
            vars->f350 = sound_play_moby_pal(6, 4, moby);
        }
    } else {
        STOP_SOUND(vars->f350);
    }
    if (hits & 0x200) {
        if (!isPlaying(vars->f356, moby)) {
            if (vars->vehicle->driver->f266D != 0) {
                Sound *sound;

                vars->f356 = sound_play_moby_pal(0xB, 0x24, moby);
                sound = sound_from_handle(vars->f356);
                if (sound != 0 && sound->f4 != 0) {
                    sound->f4->f19 |= 0x10;
                }
            } else {
                vars->f356 = sound_play_moby_pal(0xB, 4, moby);
            }
        }
    } else {
        sound_stop_handle(vars->f356);
    }
    if (vars->f2F4 != 0) {
        vars->f2F4->update_function(vars->f2F4);
        return;
    }
    moby_set_far_drawing(moby, 24.0f, -1.0f, 0.0f);
    if (vars->f358 != 0) {
        vars->f358->light_word = moby->light_word;
    }
}
