/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x2F4];
    s32 f2F4;
} MobyVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[0xAC - 0x68];
    MobyVars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x40];
    /* What a player reads who may enter the first and the second seat. */
    s32 f40;
    s32 f44;
} Kind;

typedef struct {
    u8 pad0[0x2B0];
    Moby *f2B0;
    u8 pad2B4[0x2D8 - 0x2B4];
    s32 f2D8;
    u8 pad2DC[0x324 - 0x2DC];
    Kind *f324;
    u8 pad328[0x330 - 0x328];
    s32 f330;
    u8 pad334[0x340 - 0x334];
} Vehicle;

typedef struct {
    u8 pad0[0x1A0];
    u64 f1A0;
} Pad;

typedef struct {
    s32 f0;
    u8 pad4[0xA0 - 4];
    vu0_q fA0;
    u8 padB0[0x3BA - 0xB0];
    s16 f3BA;
    u8 pad3BC[0x2EF8 - 0x3BC];
    Vehicle *f2EF8;
    u8 pad2EFC[4];
    Pad *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
    u8 pad2F14[4];
    s32 f2F18;
    s32 f2F1C;
    u8 pad2F20[0x31F0 - 0x2F20];
} Player;

typedef struct {
    s32 f0;
    u8 pad4[0x18];
} Screen;

typedef struct {
    u8 pad0[0x254];
    s32 f254;
} Game;

s32 D_002206C4 = 0;
extern s32 *hero_count_ptr;
extern Player D_00346BE0[];
extern Vehicle D_00358FA0[];
extern Screen D_003D7DC8[];
extern Game online_session_state;

extern void func_0047C138(s32, s32, s32);
extern void func_0053E0A0(Vehicle *, s32, s32, s32);
extern s32 func_00540398(Vehicle *, Player *);
extern s32 func_00540660(Vehicle *, Player *);

/* The distance between two points squared. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q offset = vu0_sub_xyz(a, b);
    vu0_q sum;

    vu0_square_self(offset);
    sum = vu0_sum_lo_xyz(offset, vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Shows the player what the seat says, or that a vehicle of kind 0x2038 is not ready. */
static __inline__ void show(Player *player, Vehicle *vehicle, s32 text) {
    if (vehicle->f2B0->fBC == 0x2038 && vehicle->f2B0->fAC->f2F4 == 0) {
        func_0047C138(player->f2F10, 7, 0x230D);
    } else {
        func_0047C138(player->f2F10, 7, text);
    }
}

/* Offers each player on foot the nearest seat, and lets the player in who presses the button. */
void vehicle_boarding_update(u8 *done) {
    Player *player;
    s32 i, k;

    for (i = 0; player = &D_00346BE0[i], i < *hero_count_ptr; i++) {
        s32 best, first, text;
        f32 nearest, distance;
        Vehicle *vehicle;
        Kind *kind;

        if (player->f2F18 != 0) {
            continue;
        }
        if (D_003D7DC8[player->f2F10].f0 != 0 && D_003D7DC8[player->f2F10].f0 != 7) {
            continue;
        }
        best = -1;
        nearest = 9999.0f;
        first = 0;
        for (k = 0; k < D_002206C4; k++) {
            vehicle = &D_00358FA0[k];
            if (vehicle == 0 || vehicle->f2B0 == 0) {
                continue;
            }
            if (vehicle->f2B0->f20 == 0xFE) {
                continue;
            }
            if (vehicle->f2B0->f20 == 0xFD) {
                continue;
            }
            if (vehicle->f2B0->f67 >= 7 && vehicle->f2B0->f67 <= 11) {
                continue;
            }
            if (vehicle->f330 != 0) {
                continue;
            }
            if (func_00540398(vehicle, player)) {
                distance = distance2(player->fA0, vehicle->f2B0->f10);
                if (distance < nearest) {
                    nearest = distance;
                    first = 1;
                    best = k;
                }
            } else if (func_00540660(vehicle, player)) {
                distance = distance2(player->fA0, vehicle->f2B0->f10);
                if (distance < nearest) {
                    nearest = distance;
                    first = 0;
                    best = k;
                }
            }
        }
        if (best < 0) {
            continue;
        }
        vehicle = &D_00358FA0[best];
        kind = vehicle->f324;
        if (done[0] == 0 && player->f3BA == 0 && (player->f2F00->f1A0 & 0x1000000002) == 0x1000000000) {
            done[0] = 1;
            player->f2F1C = 0;
            player->f2EF8 = vehicle;
            if (first) {
                player->f2F18 = 1;
                func_0053E0A0(vehicle, player->f0, 0, online_session_state.f254);
            } else {
                player->f2F18 = 2;
                func_0053E0A0(vehicle, player->f0, 1, online_session_state.f254);
            }
        } else if (first) {
            text = kind->f40;
            if (vehicle->f2D8 & 0x1000000) {
                if (text != 0) {
                    show(player, vehicle, text);
                } else {
                    func_0047C138(player->f2F10, 7, 0x25AD);
                }
            } else {
                if (text != 0) {
                    show(player, vehicle, text);
                } else {
                    func_0047C138(player->f2F10, 7, 0x8C2);
                }
            }
        } else {
            text = kind->f44;
            if (text != 0) {
                show(player, vehicle, text);
            } else {
                func_0047C138(player->f2F10, 7, 0x8C3);
            }
        }
    }
}
