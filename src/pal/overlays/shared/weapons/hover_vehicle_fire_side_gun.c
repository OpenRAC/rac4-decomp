/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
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
    u8 pad28[0xB8];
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
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[4];
    PlayerGuber *driver;
    u8 pad2BC[0x34];
    f32 speed;
    u8 pad2F4[0x18];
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
extern s32 is_multiplayer;
extern s32 guber_uid_type_shift_l04;
extern u32 guber_uid_type_mask_l04;
extern vu0_q hover_vehicle_muzzle_offsets[];
extern vu0_q D_L04_003ABD10[];
vu0_q *hover_vehicle_muzzle_offsets_ptr = hover_vehicle_muzzle_offsets;
vu0_q *D_L04_00221BAC = D_L04_003ABD10;
extern Tint D_L01_003BDE20[];

extern s32 color_mix_pal(s32, s32, f32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern Size *moby_get_damage_vars_pal(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern PlayerGuber *moby_get_guber(Moby *);
extern Shot *shot_spawn(vu0_q *, vu0_q *, f32, f32, Moby *, s32, s32 *, s32, u32);
extern void shot_set_kind_pal(Shot *, s32);
extern void shot_set_color_pal(Shot *, s32);
extern void shot_set_life_pal(Shot *, s32);
extern void shot_set_flags_pal(Shot *, s32);
extern void flash_spawn(Moby *, vu0_q, vu0_q *, s32, u32, u32, f32, f32, f32);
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
        if ((guber->uid & guber_uid_type_mask_l04) >> guber_uid_type_shift_l04) {
            guber = NULL;
        }
        player = guber;
    }
    return player;
}

/* Fires a gun of the vehicle: at a target, led by how fast it moves, or at the point aimed at. Then the muzzle flash in the vehicle's color. */
void hover_vehicle_fire_side_gun(Gun *gun, s32 unused, Moby *target) {
    vu0_q m[4];
    vu0_q from;
    vu0_q dir;
    s32 mask = 0x80000000;
    Player *player = gun->player;
    Vehicle *vehicle = player->vehicle;
    s32 team = -1;
    u32 first;
    u32 second;

    if (vehicle == NULL) {
        return;
    }
    if (vehicle->driver != NULL) {
        team = vehicle->driver->team;
    }
    moby_joint_world_matrix_pal(vehicle->moby, gun->index + 0xE, m);
    from = to_world(hover_vehicle_muzzle_offsets_ptr[gun->index], m);
    if (target != NULL) {
        f32 distance;
        PlayerGuber *guber;
        vu0_q velocity;
        f32 height = height_of(target);

        dir = vu0_sub_xyz(vu0_add_xyz(target->pos, scaled(target->up, height)), from);
        distance = length_of(dir);
        velocity = 0;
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
        dir = vu0_resize_copy(vu0_sub_xyz(gun->target, from), vehicle->speed + 1.8000001f);
    }
    gun->shot = shot_spawn(&from, &dir, 5.0f, vehicle->damage, vehicle->moby, 1, &mask, team, gun->flags);
    if (gun->shot == NULL) {
        return;
    }
    if (is_multiplayer != 1) {
        if (D_0021DEBC.strong) {
            shot_set_flags_pal(gun->shot, 0xC00);
        } else {
            shot_set_flags_pal(gun->shot, 0x800);
        }
    }
    shot_set_kind_pal(gun->shot, 0);
    shot_set_color_pal(gun->shot, vehicle->color);
    gun->shot->owner = player->id;
    shot_set_life_pal(gun->shot, 0x32);
    sound_play_moby_pal(4, 0, vehicle->moby);
    first = color_mix_pal(D_L01_003BDE20[vehicle->color].color | 0x80000000, 0x80808080, 0.25f);
    second = color_mix_pal(D_L01_003BDE20[vehicle->color].color | 0xA0000000, 0xA0808080, 0.25f);
    flash_spawn(vehicle->moby, hover_vehicle_muzzle_offsets_ptr[gun->index], &D_L04_00221BAC[gun->index], gun->index + 0xE, first, second, 0.3f, 0.4f, 1.0f);
}
