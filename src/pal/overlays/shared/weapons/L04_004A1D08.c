/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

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

typedef struct Guber {
    u32 f0;
    u8 pad4[0x14C];
    vu0_q velocity;
    u8 pad160[0x2DA0];
    s32 effect;
    u8 pad2F04[0xC];
    s32 team;
} Guber;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[4];
    Guber *gunner;
    Guber *driver;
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
extern s32 D_0021E714;
extern s32 D_0021E718;
extern s32 D_00220558;
extern u32 D_00220560;
extern vu0_q D_L04_00221C00[];
vu0_q *D_L04_00221BF0 = D_L04_00221C00;
s32 D_L04_00221BF4 = 0x80000000;
extern s32 D_221280;

extern void func_00439288(s32, s32);
extern void func_0046D160(Moby *, s32, vu0_q *);
extern Size *func_00476F70(Moby *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern Guber *func_005123A0(Moby *);
extern Shot *func_L01_00429658(vu0_q *, vu0_q *, f32, f32, Moby *, s32, s32 *, s32, u32);
extern void func_L01_00429818(Shot *, s32);
extern void func_L01_00429848(Shot *, s32);
extern void func_L01_00429858(Shot *, s32);
extern void func_L01_00429868(Shot *, s32);
extern s32 func_L04_00505D18(s32 *, Moby *, s32, s32, f32, u32);
extern Walker *func_L01_006B3F70(Moby *);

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
    Size *size = func_00476F70(moby);

    if (size != NULL) {
        height = size->height;
    }
    return height;
}

static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* A player, or none if he is out of the game. */
static __inline__ Guber *in_game(Guber *guber) {
    Guber *player = NULL;

    if (guber != NULL) {
        if ((guber->f0 & D_00220560) >> D_00220558) {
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
void func_L04_004A1D08(Gun *gun, s32 unused, Moby *target) {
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
    } else if (vehicle->gunner != NULL && D_0021E714 == 0 && D_0021E718 == 0) {
        team = vehicle->gunner->team;
    }
    func_0046D160(vehicle->moby, 0xC, m);
    from = to_world(D_L04_00221BF0[0], m);
    if (target != NULL) {
        f32 distance;
        Guber *guber;
        vu0_q velocity;
        f32 height = height_of(target);

        dir = vu0_sub_xyz(vu0_add_xyz(target->pos, scaled(target->up, height)), from);
        distance = length_of(dir);
        velocity = vu0_zero_r();
        guber = in_game(func_005123A0(target));
        if (guber != NULL) {
            velocity = guber->velocity;
        } else if (target != NULL && target->class_ != NULL && target->class_->kind == 0xD) {
            velocity = func_L01_006B3F70(target)->velocity;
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
    gun->shot = func_L01_00429658(&from, &dir, 9.0f, vehicle->damage, vehicle->moby, 1, &D_L04_00221BF4, team, gun->flags);
    if (gun->shot == NULL) {
        return;
    }
    set_owner(&gun->shot->owner, player->id);
    if (D_0021E714 != 1) {
        if (D_0021DEBC.strong) {
            func_L01_00429868(gun->shot, 0xC00);
        } else {
            func_L01_00429868(gun->shot, 0x800);
        }
    }
    func_L01_00429818(gun->shot, 2);
    func_L01_00429848(gun->shot, vehicle->color);
    func_L01_00429858(gun->shot, 0x32);
    func_004E2EF0(3, 0, vehicle->moby);
    func_L04_00505D18(&D_221280, vehicle->moby, 0xD, 0xC, 0.5f, (vehicle->color << 4) | 8);
    if (gun->armed != 0 && vehicle->driver != NULL) {
        func_00439288(0x1B, vehicle->driver->effect);
    }
    if (gun->armed == 0) {
        vehicle->moby->vars[0x317] = 0x32;
    }
}
