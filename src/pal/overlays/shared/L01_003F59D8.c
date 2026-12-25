/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0_acc.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad00[0x4C];
    s32 (*weapon)(Player *);
} PlayerClass;

struct Player {
    u8 pad0000[0x14];
    PlayerClass *class;
    u8 pad0018[8];
    vu0_q matrix[4];
    u8 pad0060[0x2300 - 0x60];
    s32 pressed;
    u8 pad2304[0x25CC - 0x2304];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 pad265B[0x2665 - 0x265B];
    u8 f2665;
    u8 pad2666[0x266D - 0x2666];
    u8 local;
    u8 pad266E[0x2E10 - 0x266E];
    s32 f2E10;
    u8 pad2E14[0x2E20 - 0x2E14];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    void *vehicle;
    u8 pad2EF8[0x2F00 - 0x2EF8];
    void *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
};

typedef struct {
    u8 pad00[0x40];
    s32 timer;
    s32 aimed;
    s32 ground;
    u8 pad4C[4];
    s32 rumble;
    Player *player;
    u8 pad58[4];
    s32 clicked;
} Vars;

struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x55 - 0x21];
    u8 f55;
    u8 pad56[0xAC - 0x56];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q matrix[3];
};

typedef struct {
    f32 x, y, z;
} Vec3;

/* What a player's weapon event brings with it. */
typedef struct {
    u8 pad00[0x34];
    Vec3 from;
    Vec3 to;
    u8 pad4C[4];
} Event;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    void (*run)(s32);
} Hook;

extern vu0_q D_L01_00220F60; /* 0.09, -0.07, -0.07, 0 */
vu0_q *D_L01_00220F70 = &D_L01_00220F60;

extern void *draw_callbacks;
extern u8 D_L01_002206F5;
extern u8 D_00220648[4];
extern s16 D_L01_003A4D50[];

extern s32 func_00436E98(s32);
extern s32 func_00439330(void *, void *);
extern void func_00439550(s32, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern s32 func_00453CE8(s32 *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_00474260(Moby *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_004902C0(void *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Player **);
extern void func_005176C8(Player *, s32);
extern s32 func_00523B98(Player *, s32, s32, s32);
extern s32 func_00523BD8(Player *, s32, s32, Event *);
extern s32 hero_action_history_has(Player *, s32, s32);
extern s32 func_L00_006CF328(Player *, s32);
extern s32 func_L01_003F5548(Moby *, vu0_q);
extern void func_L01_003F5F58(Moby *);
extern void func_L01_00418EE8(Moby *, Player *, vu0_q, vu0_q, s32, f32);
extern s32 func_L01_005DC118(s32);

/* A direction made one unit long. */
static __inline__ vu0_q by_one(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3F800000));
}

static __inline__ vu0_q quad_of(const Vec3 *v) {
    vu0_q xy = vu0_load_pair(v->x, v->y);
    vu0_q zw = vu0_load_pair(v->z, 0);

    return vu0_join(xy, zw);
}

/* 1 unless a player is firing with the trigger held. */
static __inline__ s32 is_idle(s32 kind, u8 held) {
    s32 idle = 0;

    if (kind != 8 || held == 0) {
        idle = 1;
    }
    return idle;
}

/* A point 0.37 above the origin of a player. */
static __inline__ vu0_q above(Player *player) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3EBD70A4, 0);

    return vu0_turn4(vu0_join(xy, zw), player->matrix);
}

/* Stops the rumble that the last shot started on a pad. */
static __inline__ void stop_rumble(Vars *vars, void *pad) {
    if (vars->rumble >= 0) {
        func_00439550(vars->rumble, pad);
        vars->rumble = -1;
    }
}

/* Updates a weapon that a player holds: aims it at the ground, plays its sounds and fires it. */
void func_L01_003F59D8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q tip[1];
    Event event;
    vu0_q eye;
    Point from, to;
    Player *player;
    Hook *hook;
    s32 aimed;
    s32 kind;
    s32 clear;
    s32 busy;

    if (moby->state == 0) {
        hero_find_moby_owner(moby, &vars->player);
        vars->rumble = -1;
        if (vars->player != 0) {
            func_004E2EF0(0, 0, moby);
        }
    }
    player = vars->player;
    func_0046D258(moby, 0, &eye);
    vu0_turn_held(*D_L01_00220F70, moby->matrix);
    if (moby->f55 & 2) {
        func_00474260(moby, 1, 2, 0, 0.0f);
    }
    if (player->state == 0x1D) {
        func_00453CE8(&player->f2E10);
    } else {
        player->f2E10 = 0x21;
    }
    aimed = 0;
    if (player->health > 0.0f && player->state != 0x17 && player->state != 0x18 && player->state != 0x19
        && player->state != 0x1A && (player->local == 0 || func_L01_005DC118(player->class->weapon(player)) == 0)) {
        tip[0] = above(player);
        aimed = func_L01_003F5548(moby, eye);
    }
    vars->aimed = aimed;
    if (aimed != 0 && player->vehicle == 0) {
        func_00449A28(&draw_callbacks, func_L01_003F5F58, moby);
    }
    switch (moby->state) {
    case 0:
        vars->ground = 1;
        vars->aimed = 0;
        player->f2665 = 0;
        func_00474368(moby, 1, -1);
    case 1:
        if (D_L01_002206F5 != 0 && player != 0 && player->local == 0 && func_00523B98(player, 0, 1, 0) == 0
            && func_L00_006CF328(player, 0) == 0) {
            D_00220648[3] = 1;
            break;
        }
        kind = func_00523BD8(player, 0, 1, &event);
        clear = 1;
        from.q = vu0_add_xyz(eye, by_one(player->matrix[0]));
        to.q = vu0_sub_xyz(eye, by_one(player->matrix[0]));
        hook = func_0046DD08(0x260A, 0, 4);
        if (hook != 0) {
            hook->run(0);
        }
        if (coll_test_line(&from.q, &to.q, 0x82, 0, 0) != 0) {
            clear = 0;
        }
        if (hook != 0) {
            hook->run(1);
        }
        busy = 0;
        if (hero_action_history_has(player, 0x2B, 10) != 0 || hero_action_history_has(player, 0x2C, 10) != 0) {
            busy = 1;
        }
        if (func_00436E98(player->index) != 0 || vars->ground == 0 || clear == 0 || busy != 0) {
            player->f2665 = 1;
        } else if (player->f265A == 0) {
            player->f2665 = 0;
        }
        if (player->local != 0 && player->f2665 != 0 && (func_004902C0(player->pad) & player->pressed)
            && vars->clicked == 0 && player->f265A == 0 && player->state != 0x22) {
            func_004E2EF0(3, 0, moby);
            vars->clicked = 1;
        }
        if (!(func_004902C0(player->pad) & player->pressed)) {
            vars->clicked = 0;
        }
        if (kind == 8) {
            func_005176C8(player, -1);
        }
        if (player->local != 0 && kind == 4) {
            func_004E2EF0(1, 0, moby);
        }
        if (kind == 8) {
            func_004E2EF0(2, 0, moby);
            vars->rumble = func_00439330(D_L01_003A4D50, player->pad);
            func_L01_00418EE8(moby, player, quad_of(&event.from), quad_of(&event.to), 0, 1.0f);
            func_00474260(moby, 2, 2, 0, 0.0f);
            moby->state = 3;
            vars->timer = 0x25;
        }
        if ((u8)is_idle(kind, player->f265A)) {
            stop_rumble(vars, player->pad);
        }
        break;
    case 3:
        if (func_00453CE8(&vars->timer) != 0) {
            moby->state = 1;
        }
        break;
    }
}
