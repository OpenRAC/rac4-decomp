/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0_acc.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Driver Driver;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Driver *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Driver *);
} DriverVt;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x27B - 0x20];
    u8 riding_vehicle;
} Camera;

struct Driver {
    s32 f0;
    u8 pad4[0x14 - 4];
    DriverVt *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x39C - 0xC0];
    s16 f39C;
    u8 pad39E[0x1A52 - 0x39E];
    u16 f1A52;
    u8 pad1A54[0x25CC - 0x1A54];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 pad25D8[0x266D - 0x25D8];
    u8 f266D;
    u8 pad266E[0x2EF4 - 0x266E];
    s32 f2EF4;
    u8 pad2EF8[4];
    Camera *camera;
    u8 pad2F00[0x2F10 - 0x2F00];
    s32 player_index;
};

typedef struct {
    u8 pad0[0xB0];
    vu0_q fB0;
    u8 padC0[0x1F0 - 0xC0];
    vu0_q position;
    u8 pad200[0x204 - 0x200];
    f32 f204;
    f32 yaw;
    u8 pad20C[0x224 - 0x20C];
    f32 net_pitch;
    f32 net_yaw;
    u8 pad22C[0x268 - 0x22C];
    f32 turn_speed;
    u8 pad26C[4];
    union {
        vu0_q all;
        f32 f[4];
    } f270;
    u8 pad280[0x2B0 - 0x280];
    Moby *moby;
    u8 pad2B4[0x2B8 - 0x2B4];
    Driver *driver;
    u8 pad2BC[0x2D8 - 0x2BC];
    u32 flags;
    u8 pad2DC[0x2E0 - 0x2DC];
    u8 airborne;
} Vehicle;

/* Something a vehicle can shoot at. */
typedef struct {
    vu0_q f0;
    void *f10;
    u8 pad14[0x3F - 0x14];
    u8 f3F;
} Target;

typedef struct {
    u8 pad0[0x60];
    u16 f60;
} Reaction;

typedef struct {
    s32 f0;
} Link;

typedef struct {
    u8 pad0[0xCB];
    u8 fCB;
    u8 padCC[0x130 - 0xCC];
    vu0_q f130;
    Driver *driver;
    void *f144;
    s32 state;
    u8 pad14C[0x14E - 0x14C];
    s16 is_activated;
    u8 f150[2];
    u8 pad152[0x1B8 - 0x152];
    f32 f1B8;
    u8 pad1BC[0x1D0 - 0x1BC];
    u8 f1D0[0x238 - 0x1D0];
    f32 f238;
    u8 pad23C[0x260 - 0x23C];
    f32 f260;
    u8 pad264[0x268 - 0x264];
    f32 f268;
    u8 pad26C[0x272 - 0x26C];
    u8 f272;
    u8 f273;
    s32 sound_handle;
    Vehicle *vehicle;
    s32 camera_handle;
    u8 camera_state[0x2B0 - 0x280];
    vu0_q f2B0;
    u8 pad2C0[0x30C - 0x2C0];
    void *f30C;
    u8 pad310[0x330 - 0x310];
    f32 f330;
    f32 f334;
    f32 f338;
    u8 pad33C[0x340 - 0x33C];
    vu0_q f340;
    union {
        vu0_q all;
        f32 f[4];
    } f350;
    u16 f360;
    u16 f362;
    void (*update_callback)(void);
    u8 pad368[0x3A0 - 0x368];
    f32 f3A0;
    f32 f3A4;
    u8 pad3A8[0x3AC - 0x3A8];
    s32 f3AC;
    Driver *f3B0;
    u8 pad3B4[0x3B8 - 0x3B4];
    s32 player_index;
} Vars;

/* A member of a squad. */
typedef struct {
    u8 pad0[0x672];
    u8 f672;
    u8 pad673[0x679 - 0x673];
    u8 f679;
    u8 pad67A[0x688 - 0x67A];
    u8 f688;
    u8 pad689[0x6D4 - 0x689];
    s32 f6D4;
} Member;

typedef struct {
    u8 pad0[0xAC];
    Member *fAC;
} MemberMoby;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x50 - 0x1C];
    s32 f50;
    u8 pad54[0x1D0 - 0x54];
    MemberMoby *f1D0[4];
    struct {
        u8 busy;
        u8 pad1[3];
    } f1E0[4];
} Squad;

struct Moby {
    u8 pad0[0x10];
    union {
        vu0_q all;
        f32 f[4];
    } f10;
    u8 state;
    u8 pad21[0x24 - 0x21];
    s32 class_data;
    u8 pad28[0x30 - 0x28];
    union {
        u64 all;
        struct {
            u8 f30;
            u8 pad31;
            s16 f32;
            u16 f34;
            u16 f36;
        } part;
    } f30;
    u8 pad38[0x55 - 0x38];
    u8 anim_flags;
    u8 pad56[0x64 - 0x56];
    u8 f64;
    u8 pad65[0x67 - 0x65];
    u8 f67;
    u8 pad68;
    u8 state_type;
    u16 state_frames;
    u8 pad6C[0x90 - 0x6C];
    s32 owner;
    u8 pad94[0x98 - 0x94];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    union {
        vu0_q all;
        f32 f[4];
    } fF0;
};

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

typedef struct {
    f32 value;
} FloatSetting;

typedef struct {
    s32 value;
} IntSetting;

typedef struct {
    vu0_q *value;
} VectorRef;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[16];
} Settings;

typedef struct {
    vu0_q *axis;
} AxisRef;

/* A place on the stack that is handed on by address. */
typedef struct {
    vu0_q at;
} Place;

extern Settings game_settings;
extern s32 *hero_count_ptr;
extern IntSetting game_frame_count;
extern s32 current_level;
extern IntSetting is_multiplayer;
extern IntSetting local_play_mode;
extern vu0_q turret_seat_offset[];
AxisRef turret_seat_offset_ptr = { turret_seat_offset };
extern vu0_q turret_camera_offset[];
AxisRef turret_camera_offset_ptr = { turret_camera_offset };
extern vu0_q self_driving_vehicle_start_velocity[];
AxisRef self_driving_vehicle_start_velocity_ptr = { self_driving_vehicle_start_velocity };
FloatSetting self_driving_vehicle_start_pitch_degrees = { -10.0f };
extern s32 zero_vector[2];
extern s16 D_00247C8C[];

extern s32 color_mix(s32, s32, f32);
extern Sound *sound_from_handle(s16);
extern void camera_state_reset(void *, vu0_q *, f32, f32, Moby *);
extern Link *func_0045D090(void *);
extern void message_request_once(s32, s32, s32);
extern void moby_delete(Moby *);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, s32, f32, f32, f32, f32);
extern Reaction *moby_get_reaction_vars(void *);
extern Target *moby_pvar_header_word0c(void *);
extern void moby_release_attack_slot(void *);
extern Squad *squad_get(void);
extern u8 moby_get_jump_state(void *);
extern f32 moby_get_time_scale(void *);
extern void sound_stop_handle(s32);
extern void hero_teleport(Driver *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void vehicle_event_send(Vehicle *, u32, u16, s32);
extern void func_00666450(void);
extern void vector_approach_point(vu0_q *, vu0_q *, f32);
extern void moby_get_aim_point(void *, vu0_q *, s32);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void target_marker_add(s32, Moby *, u32, f32, vu0_q *, f32, f32, s32, s32, s32, f32, f32, f32, f32);
extern s32 encounter_request_reinforcement(s32, void *, s32);
extern s32 encounter_refund_reinforcement(Moby *);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern s32 func_L01_005A2F40(void *, void *);
extern f32 difficulty_scale_value(f32);
extern vu0_q projectile_lead_target(Moby *, void *, vu0_q, f32, f32);
extern void vehicle_spawn_damage_smoke(Vehicle *, Moby *);
extern s32 vehicle_assign_seats(Moby *, s32, s32);
extern void turret_setup(Moby *);
extern void turret_seat_rider(Moby *);
extern void turret_update_rider_angle(Moby *);
extern void turret_release_occupant(Moby *);
extern void turret_camera_update(Moby *, s32);
extern void turret_fire_guns(Moby *);
extern void turret_update_firing(Moby *, s32, s32);
extern void turret_stop_pitch(Moby *);
extern void turret_update_motion(Moby *);
extern void turret_aim_at_target(Moby *);

/* Makes the three rows of a basis from its angles. */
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

/* 1 if a driver is in a state. */
static __inline__ s32 is_doing(Driver *driver, s32 state) {
    return driver->state == state;
}

/* 1 if a driver is in a state and the flag of his camera is set. */
static __inline__ s64 is_held(Driver *driver, s32 state) {
    s64 r;

    if (driver->camera != 0) {
        r = 0;
        if (driver->camera->riding_vehicle) {
            r = is_doing(driver, state);
        }
    } else {
        r = 0;
    }
    return r;
}

/* 1 the first time it is asked in a state. */
static __inline__ s32 first_run(Moby *moby) {
    u8 f = moby->fBE;

    if ((f ^ 1) & 1) {
        moby->fBE = f | 1;
        return 1;
    }
    return 0;
}

/* Turns a vector by three rows. */
static __inline__ vu0_q turn(vu0_q v, const vu0_q *m) {
    s32 acc;
    vu0_q x = m[0], y = m[1], z = m[2];

    return vu0_turn4_row(v, x, y, z, vu0_unit_r(), acc);
}

/* The length of a vector. */
static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

typedef struct {
    u8 set;
} Flag;

/* Whether two heights are close. */
static __inline__ s32 is_near(f32 a, f32 b, f32 limit) {
    Flag near;

    near.set = fabsf(a - b) <= limit;
    return near.set;
}

/* Copies the place of the body to the vehicle. */
static __inline__ void follow(Vehicle *vehicle, Moby *moby, Vars *vars) {
    vehicle->position = moby->f10.all;
    vehicle->yaw = moby->fF0.f[2];
    vehicle->f204 = vars->f260;
}

/* A part of a whole. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* A value kept between 0 and 1. */
static __inline__ f32 limited(f32 x) {
    x = x < 1.0f ? x : 1.0f;
    return x > 0.0f ? x : 0.0f;
}

/* Stops the engine sound. */
#define STOP_SOUND(moby, vars, sound)                                           \
    sound = func_00453EB0((vars)->sound_handle);                                        \
    if (sound != 0 && (moby) == sound->moby && sound->f10) {                     \
        func_004E1AE8((vars)->sound_handle);                                            \
        (vars)->sound_handle = -1;                                                      \
    }

/*
 * Per-frame update of a vehicle that can also drive and shoot by itself: takes a waiting player in, waits for a driver, rises, then either
 * drives with the player and draws its beams, or aims and fires at its target.
 */
void self_driving_vehicle_update(Moby *moby) {
    Vars *vars = moby->pvars;
    Vehicle *vehicle = vars->vehicle;
    Driver *driver;
    Sound *sound;

    if (vars->fCB == 1) {
        moby_delete(moby);
        return;
    }
    driver = 0;
    moby->anim_flags |= 0x10;
    if (vehicle != 0) {
        if (moby->state != 0 && vars->f272 != 0 && vehicle->driver == 0) {
            if (vehicle_assign_seats(moby, 1, 0) != 0) {
                Place place;

                vars->is_activated = 0;
                vars->f272 = 0;
                euler_basis(moby, moby->fF0.f);
                place.at = vu0_turn_point(*turret_seat_offset_ptr.axis, moby->basis, moby->f10.all);
                driver = vehicle->driver;
                if (driver != 0) {
                    s32 kept = driver->f2EF4;

                    driver->f2EF4 = 0;
                    hero_teleport(driver, &place.at, &moby->fF0.all, 0x98, 1, 1, 0, 1);
                    driver->f2EF4 = kept;
                }
            }
        }
        driver = vehicle->driver;
        vehicle->airborne = 0;
        if (driver != 0) {
            vars->driver = driver;
            driver->f39C = 2;
        }
        if (vars->state == 0) {
            vehicle->flags = (vehicle->flags & 0xFFFFFDFF) | 0x500;
        } else if (vars->state == 1) {
            vehicle->flags = (vehicle->flags & 0xFFFFFEFF) | 0x600;
        } else {
            vehicle->flags = vehicle->flags & 0xFFFFFCFF;
        }
    }
    if (*hero_count_ptr >= 2) {
        moby->f64 = 1;
    }
    switch (moby->state) {
    case 0:
        if ((is_multiplayer.value != 0 || local_play_mode.value != 1) && vars->f273 != 0) {
            moby_delete(moby);
            return;
        }
        turret_setup(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
    case 2:
    case 7:
        if (moby->anim_flags & 2) {
            moby_set_anim_frame(moby, 2, 0.0f);
        }
        if (moby->state == 1 || moby->state == 2) {
            if (driver != 0 && driver->f266D != 0) {
                vu0_q place;

                vu0_turn_held(*turret_seat_offset_ptr.axis, moby->basis);
                driver->methods->f3C(driver, 0x98, 1, 0, 1);
                vars->camera_handle = driver->methods->f4C(driver);
                camera_scripted_start(driver->methods->f4C(driver), driver->camera->position, &driver->camera->rotation, 3, 0x3C, 0);
                place = turn(*turret_camera_offset_ptr.axis, moby->basis);
                place = vu0_add_xyz(place, moby->f10.all);
                camera_state_reset(vars->camera_state, &place, moby->fF0.f[2], 0.0f, moby);
                if (game_settings.fA8[vehicle->driver->player_index] == 0) {
                    vars->f360 |= 8;
                }
                vars->f360 |= 1;
                vars->f334 = 1.0471976f;
                vars->f338 = -0.87266463f;
                vars->f350.f[1] = self_driving_vehicle_start_pitch_degrees.value * 0.017453292f;
                vars->f3A0 = 120.0f;
                vu0_store_x(&vars->f3A4, length_xyz(*self_driving_vehicle_start_velocity_ptr.axis));
                vars->f362 = driver->f1A52;
                vars->f3AC = driver->methods->f4C(driver);
                vars->player_index = driver->player_index;
                vars->f3B0 = driver;
                if (is_multiplayer.value == 1) {
                    vars->update_callback = func_00666450;
                }
                vars->f340 = *self_driving_vehicle_start_velocity_ptr.axis;
                vars->f350.all = *(vu0_q *)zero_vector;
                vars->f144 = 0;
                moby_set_state(moby, 3, -1);
                moby_set_anim_frame(moby, 2, 0.0f);
                break;
            } else if (vehicle->driver != 0) {
                vehicle->driver->methods->f3C(vehicle->driver, 0x98, 1, 0, 1);
                moby_set_state(moby, 4, -1);
                moby_set_anim_frame(moby, 2, 0.0f);
                break;
            }
        }
        {
            f32 z;

            if (fabsf(vu0_lane_z(moby->f10.all) - vu0_lane_z(vehicle->f270.all) + 1.0f) > 0.01f) {
                z = vu0_lane_z(moby->f10.all);
                math_approach_accel(&z, &vars->f268, vu0_load_f(&vehicle->f270.f[2]) - 1.0f, 0.00055555557f, 0.00055555557f, 0.033333335f);
                moby->f10.all = vu0_set_z(moby->f10.all, vu0_load_x(z));
            } else if (moby->state == 7) {
                moby_set_state(moby, 1, -1);
            }
        }
        if (vars->f150[1] != 0) {
            math_approach(&vars->f260, 0.0f, 0.025f);
            vars->f238 = vars->f1B8 = vars->f260;
        }
        break;
    case 3: {
        f32 z;

        if (first_run(moby)) {
            vars->f260 = 0.0f;
        }
        z = vu0_lane_z(moby->f10.all);
        math_approach_accel(&z, &vars->f268, vu0_lane_at(&vehicle->f270.f[2]), 0.0016666667f, 0.0016666667f, 0.10000001f);
        moby->f10.all = vu0_set_z(moby->f10.all, vu0_load_x(z));
        if (vars->f144 != 0) {
            Target *target = moby_pvar_header_word0c(vars->f144);

            if (target != 0 && func_L01_005A2F40(vars->f144, target)) {
                vars->f130 = target->f0;
            } else {
                vars->f130 = vu0_add_xyz(moby->f10.all, vu0_scale_lit(moby->basis[0], 5.0f));
            }
            moby->state_frames = 0;
            moby->state_type = 1;
            turret_aim_at_target(moby);
            turret_update_firing(moby, 0, 0);
            turret_update_rider_angle(moby);
        } else if (vehicle->driver == 0 || (is_held(vehicle->driver, 0x31) & 0xFF)) {
            if (vehicle->driver != 0 && (is_held(vehicle->driver, 0x31) & 0xFF) && vehicle->driver->f266D != 0) {
                vehicle_event_send(vehicle, vehicle->driver->f0, 4, -1);
            }
            turret_release_occupant(moby);
            moby_set_state(moby, 7, -1);
            STOP_SOUND(moby, vars, sound)
            break;
        } else {
            turret_camera_update(moby, 0);
            turret_update_motion(moby);
            turret_fire_guns(moby);
            turret_seat_rider(moby);
        }
        if (is_near(vu0_lane_z(moby->f10.all), vu0_lane_z(vehicle->f270.all), vars->f268)) {
            STOP_SOUND(moby, vars, sound)
            if (vars->f144 != 0) {
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 5, -1);
            }
        }
        break;
    }
    case 4:
        vector_approach_point(&moby->f10.all, &vehicle->fB0, 0.033333335f);
        angle_spring_step(&moby->fF0.f[2], &vehicle->turn_speed, 0, vehicle->net_yaw, 0.025f, 0.15f, 0.0523598827f);
        if (vehicle->driver == 0) {
            moby_set_state(moby, 1, -1);
        } else {
            vehicle->driver->fA0 = vu0_add_xyz(vu0_turn(*turret_seat_offset_ptr.axis, moby->basis), moby->f10.all);
            vehicle->driver->fB0 = moby->fF0.all;
        }
        vars->f1B8 = vehicle->net_pitch;
        vars->f238 = vehicle->net_pitch;
        turret_stop_pitch(moby);
        break;
    case 5:
        if (first_run(moby)) {
            moby->f30.part.f36 &= 0xFFEF;
        }
        if (vehicle->moby->f67 == 10) {
            break;
        }
        if (vars->f330 >= 0.9f) {
            vu0_q target;
            f32 level, far;
            s32 color;

            target_marker_add(vars->camera_handle, moby, 0x600F0FFF, 1.0f, 0, 0.0f, 90.0f, 0x57, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
            moby_get_aim_point(vars->f30C, &target, 0);
            level = vars->f330 - 0.9f;
            level = ratio(level, 1.0f - 0.9f);
            color = color_mix(0xFF0FFFFF, 0xFF0F0FFF, limited(level));
            far = ratio(vu0_read_x(length_xyz(vu0_sub_xyz(vars->f2B0, target))), 150.0f);
            target_marker_add(vars->camera_handle, moby, color, fabs_asm(0.9f - far * 0.65f), &target, 0.0f, 90.0f,
                              0x26, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            target_marker_add(vars->camera_handle, moby, 0x600FFF0F, 1.0f, 0, 0.0f, 90.0f, 0x57, -1, 4, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (vehicle->driver == 0 || (is_held(vehicle->driver, 0x31) & 0xFF) || vehicle->driver->f25D4 == 0x14) {
            if (vehicle->driver != 0 && vehicle->driver->f266D != 0 &&
                ((is_held(vehicle->driver, 0x31) & 0xFF) || vehicle->driver->f25D4 == 0x14)) {
                vehicle_event_send(vehicle, vehicle->driver->f0, 4, -1);
            }
            if (current_level >= 7 && D_00247C8C[0] == 0) {
                s32 i;

                for (i = 0; i < 4; i++) {
                    MemberMoby *body = squad_get()->f1D0[i];

                    if (body != 0) {
                        Member *member = body->fAC;
                        Squad *squad = squad_get();

                        if (((squad->f1E0[member->f672].busy ^ 1) & 1) && member->f679 == 1 && member->f688 == 0) {
                            squad->f18 = game_frame_count.value;
                            member->f6D4 = 0x2723;
                            squad->f50 = game_frame_count.value;
                            message_request_once(0x2723, 0xCB, 2);
                            break;
                        }
                    }
                }
            }
            turret_release_occupant(moby);
            moby->f30.part.f36 |= 0x10;
            moby_set_state(moby, 7, -1);
            STOP_SOUND(moby, vars, sound)
        } else {
            turret_camera_update(moby, 1);
            turret_update_motion(moby);
            turret_fire_guns(moby);
            turret_seat_rider(moby);
            follow(vehicle, moby, vars);
            vehicle->flags |= 0x800;
        }
        break;
    case 6: {
        void *enemy;
        Target *target;
        Link *link;
        s32 reacting;
        s32 dead;

        if (vehicle->moby->f67 == 10) {
            break;
        }
        enemy = vars->f144;
        target = moby_pvar_header_word0c(enemy);
        link = func_0045D090(enemy);
        reacting = moby_get_reaction_vars(enemy)->f60 != 0;
        dead = moby_get_time_scale(enemy) == 0.0f;
        if (target != 0) {
            if (target->f10 != 0) {
                f32 speed = difficulty_scale_value(1.2500001f);

                target->f0 = projectile_lead_target(moby, target->f10, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), speed, 0.0f);
            }
            switch (moby->state_type) {
            case 1:
                vars->f130 = vu0_add_xyz(moby->f10.all, vu0_scale_lit(moby->basis[0], 5.0f));
                if (func_L01_005A2F40(enemy, target) && !dead) {
                    moby->state_type = 2;
                    moby->state_frames = 0;
                }
                break;
            case 2:
                vars->f130 = target->f0;
                if (moby->state_frames > 90 && target->f3F != 0) {
                    if (link == 0 || link->f0 == 0 || encounter_request_reinforcement(link->f0, enemy, 0)) {
                        moby->state_type = 3;
                        moby->state_frames = 0;
                    }
                }
                if (!func_L01_005A2F40(enemy, target) || dead) {
                    moby->state_type = 1;
                    moby->state_frames = 0;
                }
                break;
            case 3:
                vars->f130 = target->f0;
                if (target->f3F == 0 || moby->state_frames > 120 || moby_get_jump_state(enemy) || dead) {
                    moby->state_type = 2;
                    moby->state_frames = 0;
                    encounter_refund_reinforcement(moby);
                    moby_release_attack_slot(enemy);
                }
                break;
            }
            turret_aim_at_target(moby);
            turret_update_firing(moby, moby->state_type == 3, reacting);
            turret_update_rider_angle(moby);
            follow(vehicle, moby, vars);
            vehicle->flags |= 0x800;
        }
        break;
    }
    case 8:
    case 9:
        break;
    }
    joint_layer_update(moby, vars->f150, 0, 1.0f, 0.0f);
    joint_layer_update(moby, vars->f1D0, 1, 1.0f, 0.0f);
    vehicle_spawn_damage_smoke(vehicle, moby);
}
