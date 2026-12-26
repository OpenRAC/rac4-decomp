/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q velocity;
    vu0_q turn;
    s32 shooter_index;
    s32 color;
    s32 flags;
    f32 damage;
    f32 speed;
    f32 f34;
    s32 team;
    s32 f3C;
    s16 life;
    u8 f42;
} HoverShipShotVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 alpha;
    u8 mode;
    s16 range;
    u16 flags;
    u8 pad36[0x76];
    HoverShipShotVars *vars;
    u8 padB0[8];
    struct Moby *owner;
    u8 padBC[4];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0x30C];
    s32 team;
} Player;

extern struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7;
} cheat_values;
extern struct {
    s32 value;
} is_multiplayer;
extern Moby *moby_spawn(s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern Player *func_0053CC88(Moby *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ vu0_q length_quad(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q squares = vu0_mul(v, v);
    vu0_q sum = vu0_sum_acc(squares, vu0_ones(), acc);

    saved[1] = vu0_sqrt_slot_into(sum, saved, sum);
    return saved[1];
}

/* The axes of an object that looks from one point to another. */
static __inline__ void look(vu0_q *axes, vu0_q from, vu0_q to, vu0_q up) {
    vu0_q front = unit_of(vu0_sub_xyz(to, from));
    vu0_q side = unit_of(cross(up, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* Spawns a shot at a point, turned along its velocity. */
Moby *hover_ship_shot_spawn(vu0_q *position, vu0_q *velocity, Moby *owner, s32 shooter_index, s32 color, f32 c, f32 damage) {
    Moby *shot = moby_spawn(0x15A5, 0x50);

    if (shot != 0) {
        HoverShipShotVars *vars = shot->vars;
        Player *player;

        shot->alpha = 0xFF;
        shot->range = 0xFF;
        shot->mode = 1;
        moby_set_state(shot, 1, -1);
        shot->owner = owner;
        shot->flags |= 0x41;
        shot->position = *position;
        look(shot->axes, *position, vu0_add_xyz(*position, *velocity), owner->axes[2]);
        shot->flags |= 0x100;
        vars->shooter_index = shooter_index;
        vars->color = color;
        vars->life = 0x14;
        vars->f3C = -1;
        vars->f34 = c;
        vu0_store_x(&vars->speed, length_quad(*velocity));
        vars->velocity = *velocity;
        vars->damage = damage;
        vars->flags = 0x801;
        if (is_multiplayer.value != 1 && cheat_values.f6 != 0) {
            vars->flags = 0xC01;
        }
        vars->turn = 0;
        vars->f42 = 0;
        player = func_0053CC88(owner);
        if (player != 0) {
            vars->team = player->team;
        } else {
            vars->team = -1;
        }
    }
    return shot;
}
