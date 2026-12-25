/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Shot Shot;

typedef struct {
    u8 pad0[0x40];
    vu0_q up;
    u8 pad50[0x634 - 0x50];
    void *f634;
    u8 pad638[0x1AE0 - 0x638];
    s32 f1AE0;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 f25CC;
    u8 pad25D0[0x266D - 0x25D0];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    s32 f26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *f2EF0;
    u8 pad2EF4[0x2EFC - 0x2EF4];
    vu0_q *f2EFC;
    u8 pad2F00[0x2FB0 - 0x2F00];
    f32 f2FB0;
} Player;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    s32 f24;
    u8 pad28[0x40 - 0x28];
    Player *player;
    u8 pad44[0x50 - 0x44];
    vu0_q way;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xE0 - 0xB0];
    vu0_q fE0;
};

struct Shot {
    u8 pad0[0xA8];
    void (*start)(Shot *);
    u8 padAC[0xB8 - 0xAC];
    Moby *owner;
};

typedef struct {
    vu0_q q;
} Point;

extern s32 D_0021E824;
extern vu0_q D_00242360;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00461240(s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern f32 func_00548478(s32, s32, s32, s32);
extern f32 func_00548550(s32);
extern void func_L01_00412848(Moby *, vu0_q, f32);
extern void func_L01_004129A0(vu0_q);
extern Shot *func_L01_00414928(vu0_q, vu0_q, vu0_q, vu0_q, Player *, s32, Moby *, s32, s32, s32);
extern void func_L01_00431CC8(vu0_q, vu0_q, vu0_q, s32, f32);
extern void func_L01_00431EF0(Moby *, s32, vu0_q, vu0_q, s32, f32);
extern s32 point_light_add_dynamic(vu0_q *, f32, u32, f32);

/* Whether a player holds the weapon itself. */
static __inline__ s32 holds(Player *player) {
    s32 r = 0;
    if (player != 0) {
        r = player->f25CC == 0x1D;
    }
    return r;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The way from one point to another. */
static __inline__ vu0_q between(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;
    return vu0_sub_xyz(*to, start);
}

/* The same, stored. */
static __inline__ void unit_at(vu0_q *to, vu0_q v) {
    *to = v;
    vu0_normalize(to);
}

/* A vector made one long. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* A point set to its own height less a step. */
static __inline__ vu0_q lowered(vu0_q v, f32 by) {
    return vu0_set_z(v, vu0_float_x(vec_z(v) - by));
}

/* Whether the shot of a player makes its flash here. */
static __inline__ s32 flashes(Player *player) {
    s32 r = 0;
    if (player->f25CC != 0x1D || player->f266D == 0) {
        r = 1;
    }
    return r;
}

/* Fire a player's weapon: mark the muzzle, take the way of the shot at the length the weapon has, pull the muzzle back
 * when a wall is between it and the player, make the flash for the hand or for the weapon, and create the shot.
 * Returns the point it starts from. */
vu0_q func_L01_00412C40(Moby *moby, vu0_q position, vu0_q target, s32 kind, s32 mode) {
    Vars *vars = moby->vars;
    Player *player = vars->player;
    vu0_q point, way, here;
    Point place;
    s32 seen;
    Shot *shot;

    sound_play_moby(0, 0, moby);
    point = position;
    if (D_0021E824 != 1) {
        if (vars->f20 >= 0) {
            func_00461240(vars->f20);
        }
        vars->f20 = point_light_add_dynamic(&point, 10.0f, 0xFF0000FF, 0.0f);
        vars->f24 = 30;
    }
    way = vu0_resize_copy(vars->way, func_00548550(5));
    seen = 1;
    if ((u8)holds(player) == 0 || D_0021E824 == 1) {
        func_L01_00412848(moby, position, func_00548478(player->f26E4, 5, 0, (s32)vars->player->f2FB0));
        if (player->f266D != 0) {
            seen = 0;
            if (length_of(between(&position, &moby->position)) <= 2.5f) {
                if (coll_test_line(&moby->position, &position, 0, vars->player->f634, 0) != 0) {
                    vu0_q off, step;
                    here = moby->position;
                    off = vu0_sub_xyz(D_00242360, here);
                    step = vu0_resize_at(&off, length_of(off) - 0.05f);
                    here = moby->position;
                    position = vu0_add_xyz(here, step);
                }
            }
        }
        func_L01_00431EF0(moby, 0, unit_of(way), moby->fE0, 3, 0.4f);
    } else {
        vu0_q aim, hand = lowered(*player->f2EFC, 0.123f);
        unit_at(&aim, way);
        func_L01_00431CC8(hand, aim, player->f2EF0->fE0, 1, 0.4f);
    }
    place.q = position;
    if (player->f1AE0 == 1 && (u8)holds(player) == 0 && player->f266D != 0) {
        moby_joint_world_position(moby, 13, &place.q);
    }
    shot = func_L01_00414928(place.q, target, way, vars->player->up, vars->player, kind, moby, 0, seen, mode);
    if (shot != 0) {
        shot->owner = moby;
        if (shot->start != 0) {
            shot->start(shot);
        }
    }
    if ((u8)flashes(player)) {
        func_L01_004129A0(position);
    }
    return position;
}
