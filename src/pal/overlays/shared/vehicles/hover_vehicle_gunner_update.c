/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_view_index)(Hero *);
} HeroTable;

typedef struct {
    u8 pad0[0x100];
    s32 f100[4];
    u8 pad110[0x90];
    s32 buttons;
} Pad;

struct Hero {
    u8 pad0[0x14];
    HeroTable *methods;
    u8 pad18[0x3BA - 0x18];
    s16 input_lock_timer;
    u8 pad3BC[0x1A52 - 0x3BC];
    u16 f1A52;
    u8 pad1A54[0x266D - 0x1A54];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *view_camera;
    Pad *f2F00;
    u8 pad2F04[0xC];
    s32 player_index;
    u8 pad2F14[0x2FEA - 0x2F14];
    u8 net_slot;
};

typedef struct {
    u8 pad0[0x230];
    union {
        vu0_q q;
        f32 f[4];
    } f230, f240;
    u8 pad250[0x2B0 - 0x250];
    void *moby;
    u8 pad2B4[8];
    Hero *passenger;
    u8 pad2C0[0x2E8 - 0x2C0];
    f32 health;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    vu0_q camera_state;
    u8 pad180[0x30];
    f32 f1B0;
    u8 pad1B4[4];
    f32 f1B8, f1BC, f1C0, f1C4;
    u8 pad1C8[4];
    f32 f1CC;
    f32 f1D0;
    u8 pad1D4[4];
    f32 f1D8, f1DC;
    u8 pad1E0[0xC];
    f32 f1EC;
    u8 pad1F0[0xC];
    s32 lock_target;
    u8 pad200[0x10];
    vu0_q f210;
    f32 lock_progress, f224, f228;
    u8 pad22C[4];
    vu0_q f230;
    union {
        vu0_q q;
        f32 f[4];
    } f240;
    u16 f250;
    u16 f252;
    void *f254;
    u8 pad258[0x28];
    vu0_q aim_point;
    f32 f290;
    s32 f294;
    u8 pad298[4];
    s32 camera_handle;
    Hero *gunner;
    u8 pad2A4[4];
    s32 player_index;
    u8 pad2AC[0x317 - 0x2AC];
    u8 reload_frames;
    u8 pad318[0xC];
    f32 aim_yaw, aim_pitch;
    u8 camera_index;
    u8 pad32D;
    u8 f32E;
    u8 pad32F[0x11];
    f32 f340, f344;
    u8 pad348[0x28];
    vu0_q f370;
    u8 pad380[0x430 - 0x380];
    vu0_q joints[16][4];
} VehicleVars;

typedef struct {
    u8 pad0[0x67];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    struct {
        VehicleVars v;
    } *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

typedef struct {
    u8 pad0[0xA8];
    u8 control_schemes[8];
} Options;

extern vu0_q D_L04_00221BC0[1];
vu0_q *D_L04_00221BD0[1] = {D_L04_00221BC0};
extern s32 is_multiplayer[1];
extern Options game_settings;
extern vu0_q D_L00_00222390;
extern void aim_search_update(void);
extern void camera_end_scripted_mode(s32, s32);
extern s32 timer_tick_byte(void *);
extern s32 fill_words(void *, s32, s32);
extern f32 angle_sub_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void camera_state_reset(void *, vu0_q *, f32, f32, Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 angle_spring_step(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void camera_first_person_update(void *, void *, vu0_q *, void *, vu0_q *, s32, f32, s32);
extern void moby_get_aim_point(s32, vu0_q *, s32);
extern void camera_scripted_start(s32, vu0_q, void *, s32, s32, s32);
extern void target_marker_add(s32, void *, u32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void camera_scripted_set_limited_view(void *, s32);
extern s32 shot_net_note_fired(Hero *, s32, u8, s32, vu0_q *, s32);
extern void hover_vehicle_get_gunner_joint_position(Moby *, vu0_q *);

/* The length of a vector. */
static __inline__ vu0_q length_x(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

/* The length of a vector, where the root goes into the register of the squares. */
static __inline__ vu0_q length_into(vu0_q v) {
    vu0_q saved[2];
    vu0_q square = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(square, vu0_ones()), saved, square);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q b, vu0_q a) {
    return vu0_read_x(length_x(vu0_sub_xyz(a, b)));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Turns the turret and its barrel. */
static __inline__ void turn_turret(VehicleVars *vars, f32 yaw, f32 pitch) {
    vars->joints[8][0] = vu0_axis_quat_read(2, yaw);
    vars->joints[9][0] = vu0_axis_quat_read(1, pitch);
}

/* Marks a target on the screen of the hero's player. */
static __inline__ void mark(Hero *hero, void *target, u32 color, vu0_q *place, s32 sprite, f32 alpha) {
    if (hero->is_local != 0) {
        target_marker_add(hero->methods->get_view_index(hero), target, color, alpha, place, sprite, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* The turret of a vehicle's passenger: aims it with the passenger's camera, marks the target and fires;
 * without a passenger it goes back to rest. */
void hover_vehicle_gunner_update(Moby *moby) {
    VehicleVars *vars = &moby->vars->v;
    Vehicle *vehicle = *(Vehicle **)((u8 *)vars + 0x2D0);
    Hero *hero = vehicle->passenger;

    if (hero->is_local != 0 && vehicle->health > 0.0f && moby->f67 != 10 && moby->f67 != 11 && moby->f67 != 7 && moby->f67 != 8) {
        vu0_q aim;
        vu0_q muzzle;
        vu0_q target;
        vu0_q shot;
        f32 lock;
        s32 kind;

        if (vars->camera_index == 0x40 || vars->camera_index == 0x7F) {
            vu0_q seat;

            if (vars->aim_yaw == -999.0f) {
                vars->aim_yaw = moby->yaw;
            }
            vehicle->f240.f[0] = 0.0f;
            vehicle->f240.f[1] = vars->aim_pitch;
            vehicle->f240.f[2] = vars->aim_yaw;
            vehicle->f230.q = vehicle->f240.q;
            vars->camera_index = hero->net_slot;
            camera_scripted_start(hero->net_slot, *hero->view_camera, hero->view_camera + 1, 3, 60, 0);
            vars->f32E = 0;
            hover_vehicle_get_gunner_joint_position(moby, &seat);
            camera_state_reset(&vars->camera_state, &seat, moby->yaw, 0.0f, moby);
            vars->f250 = 1;
            if (game_settings.control_schemes[hero->player_index] != 2) {
                vars->f250 = 9;
            }
            vars->f224 = 0.05235988f;
            vars->f228 = -1.0471976f;
            vars->f290 = 75.0f;
            vu0_store_x((f32 *)&vars->f294, length_into(*D_L04_00221BD0[0]));
            vars->f1D8 *= 0.6f; vars->f1DC *= 0.6f;
            vars->f1B8 *= 0.75f; vars->f1C0 *= 0.75f; vars->f1BC *= 0.75f; vars->f1C4 *= 0.75f;
            vars->f1EC = 0.06981317f;
            vars->f1CC = 0.0f;
            vars->f252 = hero->f1A52;
            if (is_multiplayer[0] == 1) {
                vars->f254 = aim_search_update;
            }
            vars->camera_handle = hero->methods->get_view_index(hero);
            vars->player_index = hero->player_index;
            vars->gunner = hero;
            vars->f230 = *D_L04_00221BD0[0];
            vars->f240.q = D_L00_00222390;
            vars->f240.f[1] = 0.2617994f;
            vars->reload_frames = 50;
            return;
        }
        hover_vehicle_get_gunner_joint_position(moby, &aim);
        kind = -1;
        if (game_settings.control_schemes[hero->player_index] == 2) {
            kind = 2;
        }
        if (kind == 0) {
            vars->f250 |= 8;
        } else {
            vars->f250 &= 0xFFF7;
        }
        if (hero->input_lock_timer == 0) {
            camera_first_person_update(&vars->camera_state, hero->f2F00, &aim, &vars->f370, &aim, game_settings.control_schemes[hero->player_index], 1.0f, 0);
        } else {
            u8 empty[0x5C0];

            fill_words(empty, 0, sizeof(empty));
            camera_first_person_update(&vars->camera_state, empty, &aim, &vars->f370, &aim, game_settings.control_schemes[hero->player_index], 1.0f, 0);
        }
        camera_scripted_set_limited_view(&vars->camera_state, vars->camera_index);
        lock = 0.0f;
        vars->aim_yaw = vars->f1B0;
        vars->aim_pitch = vars->f1D0;
        turn_turret(vars, angle_sub_pal(vars->aim_yaw, moby->yaw), vars->aim_pitch + 0.2617994f);
        moby_joint_world_position_pal(moby, 12, &muzzle);
        if (vars->lock_progress >= 0.75f) {
            lock = (vars->lock_progress - 0.75f) / (1.0f - 0.75f);
        }
        if (lock != 0.0f) {
            u32 color;
            f32 gap;
            f32 lead;
            f32 alpha;

            moby_get_aim_point(vars->lock_target, &target, 0);
            mark(hero, moby, 0xFF0F0FFF, 0, 0x57, 0.7f);
            color = color_mix_pal(0xFF0FFFFF, 0xFF0F0FFF, lock);
            gap = distance(target, muzzle);
            alpha = fabs_asm(0.9f - gap * 0.65f / 150.0f);
            mark(hero, vehicle->moby, color, &target, 0x26, alpha);
            lead = gap / 1.8000001f * lock;
            target = vu0_add_xyz(target, vu0_scale_xyz(vars->f210, vu0_float_x(lead)));
            shot = vu0_sub_xyz(target, muzzle);
        } else {
            mark(hero, moby, 0x800FFF0F, 0, 0x57, 0.7f);
            shot = vu0_sub_xyz(vars->aim_point, muzzle);
        }
        if (dot(shot, vars->camera_state) > 0.0f) {
            shot = vu0_resize_at(&shot, 1.8000001f);
        } else {
            shot = vu0_resize_at(&vars->camera_state, 1.8000001f);
        }
        if (hero->input_lock_timer == 0 && (hero->f2F00->buttons & 0x28) && vars->reload_frames == 0) {
            shot_net_note_fired(hero, 8, 0, vars->lock_target, &shot, 1);
            vars->reload_frames = 50;
        }
        timer_tick_byte(&vars->reload_frames);
        vehicle->f230.f[1] = vars->aim_pitch;
        vehicle->f230.f[2] = vars->aim_yaw;
        return;
    }
    if (vars->camera_index == 0x40) {
        if (vars->aim_yaw == -999.0f) {
            vars->aim_yaw = moby->yaw;
        }
        vehicle->f240.f[0] = 0.0f;
        vehicle->f240.f[1] = vars->aim_pitch;
        vehicle->f240.f[2] = vars->aim_yaw;
        vars->camera_index = 0x7F;
        vars->f32E = 0;
        vars->reload_frames = 50;
        return;
    }
    if (vars->camera_index != 0x7F && moby->f67 == 9) {
        vu0_q rest;

        hover_vehicle_get_gunner_joint_position(moby, &rest);
        hero->f2F00->f100[2] = 0;
        hero->f2F00->f100[3] = 0;
        hero->f2F00->f100[0] = 0;
        hero->f2F00->f100[1] = 0;
        camera_first_person_update(&vars->camera_state, hero->f2F00, &rest, &vars->f370, &rest, -1, 1.0f, 0);
        camera_scripted_set_limited_view(&vars->camera_state, vars->camera_index);
    }
    if (moby->f67 == 11 && vars->camera_index != 0x7F) {
        camera_end_scripted_mode(vars->camera_index, 0);
    }
    angle_spring_step(&vars->aim_yaw, vehicle->f240.f[2], &vars->f340, 0.020943953f, 0.0034906587f, 0.10471976f, 0);
    angle_spring_step(&vars->aim_pitch, vehicle->f240.f[1], &vars->f344, 0.020943953f, 0.0034906587f, 0.06981318f, 0);
    turn_turret(vars, angle_sub_pal(vars->aim_yaw, moby->yaw), vars->aim_pitch + 0.2617994f);
    timer_tick_byte(&vars->reload_frames);
}
