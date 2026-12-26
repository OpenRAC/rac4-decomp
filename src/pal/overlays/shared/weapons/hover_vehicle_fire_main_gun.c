/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

typedef struct Class {
    u8 pad0[0x46];
    u8 kind;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class *class_;
    u8 pad28[0x84];
    u8 *vars;
    u8 padB0[0x30];
    vu0_q up;
} Moby;

typedef struct PlayerGuber {
    u32 uid;
    u8 pad4[0x14C];
    vu0_q velocity;
    u8 pad160[0x2DA0];
    s32 effect;
    u8 pad2F04[0xC];
    s32 team;
} PlayerGuber;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[4];
    PlayerGuber *gunner;
    PlayerGuber *driver;
    u8 pad2C0[0x30];
    f32 speed;
    u8 pad2F4[0x18];
    s32 color;
    u8 pad310[0xC];
    f32 damage;
} Vehicle;

typedef struct Player {
    s32 id;
    u8 pad4[0x2EF0];
    Vehicle *vehicle;
} Player;

typedef struct Shot {
    u8 pad0[0x90];
    s32 owner;
} Shot;

typedef struct Gun {
    Shot *shot;
    u8 armed;
    u8 pad5[0x13];
    Player *player;
    u8 pad1C[0x14];
    u32 flags;
    u8 pad34[0xC];
    vu0_q target;
} Gun;

typedef struct Size {
    u8 pad0[0x14];
    f32 height;
} Size;

typedef struct Walker {
    u8 pad0[0x250];
    vu0_q velocity;
} Walker;

typedef struct Options {
    u8 pad0[2];
    u8 strong;
} Options;

extern Options D_0021DEBC;
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern s32 guber_uid_type_shift_l04;
extern u32 guber_uid_type_mask_l04;
extern vu0_q hover_vehicle_main_gun_muzzle[];
vu0_q *hover_vehicle_main_gun_muzzle_ptr = hover_vehicle_main_gun_muzzle;
s32 D_L04_00221BF4 = 0x80000000;
extern s32 D_221280;

extern void rumble_start_id(s32, s32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern Size *moby_get_damage_vars_pal(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern PlayerGuber *moby_get_guber(Moby *);
extern Shot *shot_spawn(vu0_q *, vu0_q *, f32, f32, Moby *, s32, s32 *, s32, u32);
extern void shot_set_kind_pal(Shot *, s32);
extern void shot_set_color_pal(Shot *, s32);
extern void shot_set_life_pal(Shot *, s32);
extern void shot_set_flags_pal(Shot *, s32);
extern s32 func_L04_00505D18(s32 *, Moby *, s32, s32, f32, u32);
extern Walker *vehicle_find_by_moby(Moby *);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), ones), saved));
}

/* A point brought from the space of a matrix into the world. */
static __inline__ vu0_q to_world(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* The height at which to aim at a moby. */
static __inline__ f32 height_of(Moby *moby) {
    f32 height = 0.1f;
    Size *size = moby_get_damage_vars_pal(moby);

    if (size != NULL) {
        height = size->height;
    }
    return height;
}

static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* A player, or none if he is out of the game. */
static __inline__ PlayerGuber *in_game(PlayerGuber *guber) {
    PlayerGuber *player = NULL;

    if (guber != NULL) {
        if ((guber->uid & guber_uid_type_mask_l04) >> guber_uid_type_shift_l04) {
            guber = NULL;
        }
        player = guber;
    }
    return player;
}

/* Names the player that a shot belongs to. */
static __inline__ void set_owner(s32 *owner, s32 id) {
    *owner = id;
}

/* Fires the vehicle's big gun: at a target, led by how fast it moves, or at the point aimed at. */
void hover_vehicle_fire_main_gun(Gun *gun, s32 unused, Moby *target) {
    vu0_q m[4];
    vu0_q from;
    vu0_q dir;
    Player *player = gun->player;
    Vehicle *vehicle = player->vehicle;
    s32 team = -1;

    if (vehicle == NULL) {
        return;
    }
    if (vehicle->driver != NULL) {
        team = vehicle->driver->team;
    } else if (vehicle->gunner != NULL && is_multiplayer == 0 && local_play_mode == 0) {
        team = vehicle->gunner->team;
    }
    moby_joint_world_matrix_pal(vehicle->moby, 0xC, m);
    from = to_world(hover_vehicle_main_gun_muzzle_ptr[0], m);
    if (target != NULL) {
        f32 distance;
        PlayerGuber *guber;
        vu0_q velocity;
        f32 height = height_of(target);

        dir = vu0_sub_xyz(vu0_add_xyz(target->pos, scaled(target->up, height)), from);
        distance = length_of(dir);
        velocity = vu0_zero_r();
        guber = in_game(moby_get_guber(target));
        if (guber != NULL) {
            velocity = guber->velocity;
        } else if (target != NULL && target->class_ != NULL && target->class_->kind == 0xD) {
            velocity = vehicle_find_by_moby(target)->velocity;
        }
        if (0.0f < distance) {
            velocity = scaled(velocity, 15.0f / distance);
            dir = scaled(dir, (vehicle->speed + 1.8000001f) / distance);
        } else {
            velocity = vu0_scale_xyz(velocity, vu0_const_x(0x41700000));
            dir = scaled(dir, vehicle->speed + 1.8000001f);
        }
        dir = vu0_add_xyz(dir, velocity);
    } else {
        dir = gun->target;
    }
    gun->shot = shot_spawn(&from, &dir, 9.0f, vehicle->damage, vehicle->moby, 1, &D_L04_00221BF4, team, gun->flags);
    if (gun->shot == NULL) {
        return;
    }
    set_owner(&gun->shot->owner, player->id);
    if (is_multiplayer != 1) {
        if (D_0021DEBC.strong) {
            shot_set_flags_pal(gun->shot, 0xC00);
        } else {
            shot_set_flags_pal(gun->shot, 0x800);
        }
    }
    shot_set_kind_pal(gun->shot, 2);
    shot_set_color_pal(gun->shot, vehicle->color);
    shot_set_life_pal(gun->shot, 0x32);
    sound_play_moby_pal(3, 0, vehicle->moby);
    func_L04_00505D18(&D_221280, vehicle->moby, 0xD, 0xC, 0.5f, (vehicle->color << 4) | 8);
    if (gun->armed != 0 && vehicle->driver != NULL) {
        rumble_start_id(0x1B, vehicle->driver->effect);
    }
    if (gun->armed == 0) {
        vehicle->moby->vars[0x317] = 0x32;
    }
}
