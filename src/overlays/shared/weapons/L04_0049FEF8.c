/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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

typedef struct Guber {
    u32 f0;
    u8 pad4[0x14C];
    vu0_q velocity;
    u8 pad160[0x2DB0];
    s32 team;
} Guber;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[4];
    Guber *driver;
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

extern Options D_0021DE34;
extern s32 D_0021E694;
extern s32 D_002204A0;
extern u32 D_002204A8;
extern vu0_q D_003ABCB0[];
extern vu0_q D_003ABCD0[];
vu0_q *D_00221AF8 = D_003ABCB0;
vu0_q *D_00221AFC = D_003ABCD0;
extern Tint D_003B5CA0[];

extern s32 color_mix(s32, s32, f32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern Size *func_00476690(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Guber *func_005112C8(Moby *);
extern Shot *func_L01_004289F0(vu0_q *, vu0_q *, f32, f32, Moby *, s32, s32 *, s32, u32);
extern void func_L01_00428BB0(Shot *, s32);
extern void func_L01_00428BE0(Shot *, s32);
extern void func_L01_00428BF0(Shot *, s32);
extern void func_L01_00428C00(Shot *, s32);
extern void func_L01_00441588(Moby *, vu0_q, vu0_q *, s32, u32, u32, f32, f32, f32);
extern Walker *func_L01_006AE9E8(Moby *);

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
    Size *size = func_00476690(moby);

    return size != NULL ? size->height : 0.1f;
}

static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* A player, or none if he is out of the game. */
static __inline__ Guber *in_game(Guber *guber) {
    Guber *player = NULL;

    if (guber != NULL) {
        if ((guber->f0 & D_002204A8) >> D_002204A0) {
            guber = NULL;
        }
        player = guber;
    }
    return player;
}

/* Fires a gun of the vehicle: at a target, led by how fast it moves, or at the point aimed at. Then the muzzle flash in the vehicle's color. */
void func_L04_0049FEF8(Gun *gun, s32 unused, Moby *target) {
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
    moby_joint_world_matrix(vehicle->moby, gun->index + 0xE, m);
    from = to_world(D_00221AF8[gun->index], m);
    if (target != NULL) {
        f32 distance;
        Guber *guber;
        vu0_q velocity;
        f32 height = height_of(target);

        dir = vu0_sub_xyz(vu0_add_xyz(target->pos, scaled(target->up, height)), from);
        distance = length_of(dir);
        velocity = 0;
        guber = in_game(func_005112C8(target));
        if (guber != NULL) {
            velocity = guber->velocity;
        } else if (target != NULL && target->class_ != NULL && target->class_->kind == 0xD) {
            velocity = func_L01_006AE9E8(target)->velocity;
        }
        if (0.0f < distance) {
            velocity = scaled(velocity, 15.0f / distance);
            dir = scaled(dir, (vehicle->speed + 1.5000001f) / distance);
        } else {
            velocity = vu0_scale_xyz(velocity, vu0_const_x(0x41700000));
            dir = scaled(dir, vehicle->speed + 1.5000001f);
        }
        dir = vu0_add_xyz(dir, velocity);
    } else {
        dir = vu0_resize_copy(vu0_sub_xyz(gun->target, from), vehicle->speed + 1.5000001f);
    }
    gun->shot = func_L01_004289F0(&from, &dir, 5.0f, vehicle->damage, vehicle->moby, 1, &mask, team, gun->flags);
    if (gun->shot == NULL) {
        return;
    }
    if (D_0021E694 != 1) {
        if (D_0021DE34.strong) {
            func_L01_00428C00(gun->shot, 0xC00);
        } else {
            func_L01_00428C00(gun->shot, 0x800);
        }
    }
    func_L01_00428BB0(gun->shot, 0);
    func_L01_00428BE0(gun->shot, vehicle->color);
    gun->shot->owner = player->id;
    func_L01_00428BF0(gun->shot, 0x3C);
    sound_play_moby(4, 0, vehicle->moby);
    first = color_mix(D_003B5CA0[vehicle->color].color | 0x80000000, 0x80808080, 0.25f);
    second = color_mix(D_003B5CA0[vehicle->color].color | 0xA0000000, 0xA0808080, 0.25f);
    func_L01_00441588(vehicle->moby, D_00221AF8[gun->index], &D_00221AFC[gun->index], gun->index + 0xE, first, second, 0.3f, 0.4f, 1.0f);
}
