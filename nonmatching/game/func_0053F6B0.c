/* Not matching yet: BYTES 17/800 (5 words differ) (tools/try_func.py func_0053F6B0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    Class *f24;
    u8 pad28[0x2C - 0x28];
    u8 f2C;
    u8 pad2D[0x31 - 0x2D];
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u16 f34;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    s16 fBC;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
} Moby;

struct Player;

typedef struct {
    u8 pad0[0x90];
    void (*f90)(Moby *, struct Player *);
} Methods;

typedef struct {
    u8 pad0[0x20];
    u8 f20[0x2B0 - 0x20];
    Moby *moby;
    u8 pad2B4[0x2B8 - 0x2B4];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[0x304 - 0x2DC];
    s32 f304;
    u8 pad308[0x324 - 0x308];
    Methods *f324;
} Vehicle;

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q position;
    vu0_q fB0;
    u8 padC0[0x2EF4 - 0xC0];
    Vehicle *vehicle;
    u8 pad2EF8[0x2F4C - 0x2EF8];
    Moby *f2F4C;
    s32 f2F50;
    u8 pad2F54[0x31F0 - 0x2F54];
} Player;

typedef struct {
    void (*f0)(Moby *);
} Hook;

extern s32 D_00172378[];
extern s32 *D_0021DDA4;
extern s32 D_0021DDB8;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
s32 D_00220DD0 = 2700;
s32 D_00220DD4 = 1800;
extern Player D_00339500[];
extern Hook *func_0046D428(s32, s32, s32);
extern s32 func_0053CC50(void);
extern Vehicle *func_0053CC58(s32);
extern void func_0053D1D0(Vehicle *, Player *);
extern void func_0053F590(Vehicle *);
extern void func_0054B010(u8 *, vu0_q *, s32);

static __inline__ Player *other_player(Player *player) {
    Player *other = D_00339500;
    s32 i;

    for (i = 0; i < *D_0021DDA4; ) {
        if (other != player) {
            break;
        }
        i++;
        other = &D_00339500[i];
    }
    return other;
}

static __inline__ s32 may_call(s32 left, s32 delay, s32 now, Player *other) {
    s32 may = 0;

    if (now < left + delay || (other->vehicle != NULL && other->vehicle->moby->fBC == 0x2054)
        || (other->f2F4C != NULL && other->f2F4C->fBC == 0x2054 && now < other->f2F50 + D_00220DD4)) {
        may = 1;
    }
    return may;
}

static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_reduce_xyz(vu0_mul(v, v), vu0_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

static __inline__ void enter(Player *player, Moby *moby, Methods *methods) {
    if (methods->f90 != NULL) {
        methods->f90(moby, player);
    }
}

/* Brings the player's hoverbike back to him: takes a free one, the farthest from the other player unless one is hidden, and seats him in it. */
s32 func_0053F6B0(Player *player) {
    if (D_0021EDD4 == 0 && D_0021EDD8 == 1 && player->f2F4C != NULL && player->f2F4C->fBC == 0x2054) {
        Player *other;

        other = other_player(player);
        if (may_call(player->f2F50, D_00220DD0, D_0021DDB8, other)) {
            f32 farthest = 0.0f;
            Vehicle *vehicle = func_0053CC58(0);
            Vehicle *best = NULL;
            s32 i = 0;

            while (i < func_0053CC50()) {
                if (vehicle != NULL && vehicle->moby != NULL && vehicle->moby->fBC == 0x2054 && vehicle->f2B8 == 0 && vehicle->f2BC == 0) {
                    f32 distance;

                    if (vehicle->moby->f67 == 7 || vehicle->moby->f67 == 8 || (vehicle->moby->f34 & 1)) {
                        best = vehicle;
                        break;
                    }
                    distance = distance2(vehicle->moby->position, other->position);
                    if (vehicle->moby->f31 == 0) {
                        distance += 25.0f;
                    }
                    if (distance > farthest) {
                        farthest = distance;
                        best = vehicle;
                    }
                }
                i++;
                vehicle = func_0053CC58(i);
            }
            if (best != NULL) {
                Methods *methods = best->f324;

                best->moby->position = player->position;
                best->moby->fF0 = player->fB0;
                best->moby->f98 = best->moby->f24->f10;
                best->moby->f34 &= ~0x41;
                best->moby->f67 = 0;
                best->f304 = 0;
                best->moby->f2C = 0xFF;
                func_0054B010(best->f20, &best->moby->position, D_00172378[0]);
                best->f2D8 |= 8;
                func_0053F590(best);
                enter(player, best->moby, methods);
                func_0053D1D0(best, player);
                func_0046D428(best->moby->fBC, 0, 4)->f0(best->moby);
                return 1;
            }
        }
    }
    return 0;
}
