/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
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
    u8 pad28[0x98];
    vu0_q ahead;
    u8 padD0[0x10];
    vu0_q up;
} Moby;

typedef struct PlayerGuber {
    u32 uid;
    u8 pad4[0x14C];
    vu0_q velocity;
    u8 pad160[0x2DB0];
    s32 team;
} PlayerGuber;

typedef struct Vehicle {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x50];
    Moby *moby;
    u8 pad2B4[4];
    PlayerGuber *driver;
    u8 pad2BC[0x34];
    u8 pad2F0[0x1C];
    s32 color;
    u8 pad310[8];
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
    u8 pad4[3];
    u8 index;
    u8 pad8[0x10];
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

typedef struct Tint {
    s32 color;
    s32 pad[3];
} Tint;

typedef struct Options {
    u8 pad0[2];
    u8 strong;
} Options;

extern Options D_0021DEBC;
extern s32 D_0021EE54;
extern s32 D_00220C20;
extern u32 D_00220C28;
extern vu0_q winged_vehicle_muzzle_offsets[];
extern vu0_q D_L02_003ACB20[];
vu0_q *winged_vehicle_muzzle_points_pointer = winged_vehicle_muzzle_offsets;
vu0_q *D_L02_00222278 = D_L02_003ACB20;
extern Tint D_L01_003BDE20[];

extern u32 color_mix_pal(s32, s32, f32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern Size *moby_get_damage_vars_pal(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern PlayerGuber *moby_get_guber(Moby *);
extern Shot *shot_spawn(vu0_q *, vu0_q *, f32, f32, Moby *, s32, s32 *, s32, u32);
extern void shot_set_kind_pal(Shot *, s32);
extern void shot_set_color_pal(Shot *, s32);
extern void shot_set_life_pal(Shot *, s32);
extern void shot_set_flags_pal(Shot *, s32);
extern void flash_spawn(Moby *, vu0_q, f32, f32, vu0_q *, s32, u32, u32, f32);
extern Walker *vehicle_find_by_moby(Moby *);

/* The product of two vectors as a number. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), ones);
    return vu0_read_x(sum[0]);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v, vu0_q ones) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), ones), saved));
}

/* A point brought from the space of a matrix into the world. */
static __inline__ vu0_q to_world(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* The height at which to aim at a moby. */
static __inline__ f32 height_of(Moby *moby) {
    Size *size = moby_get_damage_vars_pal(moby);

    return size != NULL ? size->height : 0.1f;
}

static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* A player, or none if he is out of the game. */
static __inline__ PlayerGuber *in_game(PlayerGuber *guber) {
    PlayerGuber *player = NULL;

    if (guber != NULL) {
        if ((guber->uid & D_00220C28) >> D_00220C20) {
            guber = NULL;
        }
        player = guber;
    }
    return player;
}

/* Fires a gun of the flying vehicle, faster when it flies forward: at a target, led by how fast it moves, or at the point aimed at. Then the muzzle flash in the vehicle's color. */
void winged_vehicle_fire_gun(Gun *gun, s32 unused, Moby *target) {
    vu0_q m[4];
    vu0_q from;
    vu0_q dir;
    s32 mask = 0x80000000;
    Player *player = gun->player;
    Vehicle *vehicle = player->vehicle;
    s32 team = -1;
    u32 flash_color;
    u32 flash_rim_color;
    f32 speed;
    vu0_q ones;

    if (vehicle == NULL) {
        return;
    }
    if (vehicle->driver != NULL) {
        team = vehicle->driver->team;
    }
    ones = vu0_ones();
    moby_joint_world_matrix_pal(vehicle->moby, gun->index, m);
    from = to_world(winged_vehicle_muzzle_points_pointer[gun->index], m);
    speed = 1.9200001f + dot_of(vehicle->velocity, vehicle->moby->ahead, ones);
    if (target != NULL) {
        f32 distance;
        PlayerGuber *guber;
        vu0_q velocity;
        f32 height = height_of(target);

        dir = vu0_sub_xyz(vu0_add_xyz(target->pos, scaled(target->up, height)), from);
        distance = length_of(dir, ones);
        velocity = 0;
        guber = in_game(moby_get_guber(target));
        if (guber != NULL) {
            velocity = guber->velocity;
        } else if (target != NULL && target->class_ != NULL && target->class_->kind == 0xD) {
            velocity = vehicle_find_by_moby(target)->velocity;
        }
        if (0.0f < distance) {
            dir = scaled(dir, speed / distance);
            velocity = scaled(velocity, 15.0f / distance);
        } else {
            dir = scaled(dir, speed);
            velocity = vu0_scale_xyz(velocity, vu0_const_x(0x41700000));
        }
        dir = vu0_add_xyz(dir, velocity);
    } else {
        dir = vu0_sub_xyz(gun->target, from);
        dir = vu0_resize_by(&dir, 1.9200001f, ones);
    }
    gun->shot = shot_spawn(&from, &dir, 4.0f, vehicle->damage, vehicle->moby, 1, &mask, team, gun->flags);
    if (gun->shot == NULL) {
        return;
    }
    if (D_0021EE54 != 1) {
        if (D_0021DEBC.strong) {
            shot_set_flags_pal(gun->shot, 0xC00);
        } else {
            shot_set_flags_pal(gun->shot, 0x800);
        }
    }
    shot_set_kind_pal(gun->shot, 1);
    shot_set_color_pal(gun->shot, vehicle->color);
    gun->shot->owner = player->id;
    shot_set_life_pal(gun->shot, 0x32);
    sound_play_moby_pal(1, 0, vehicle->moby);
    flash_color = color_mix_pal(D_L01_003BDE20[vehicle->color].color | 0x80000000, 0x80808080, 0.25f);
    flash_rim_color = color_mix_pal(D_L01_003BDE20[vehicle->color].color | 0xA0000000, 0xA0808080, 0.25f);
    flash_spawn(vehicle->moby, winged_vehicle_muzzle_points_pointer[gun->index], 0.25f, 0.35f, &D_L02_00222278[gun->index], gun->index, flash_color, flash_rim_color, 1.0f);
}
