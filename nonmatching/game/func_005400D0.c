/* Not matching yet: BYTES 4/468 (tools/try_func.py func_005400D0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 f4;
} Link;

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x251C];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x91C];
    s32 f2EF4;
    u8 pad2EF8[0x1C];
    s32 f2F14;
    u8 pad2F18[0x10];
    Link *f2F28;
} Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x10];
    u8 f30;
    u8 pad31[0x8D];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[0x2C];
    s32 f48;
} Item;

extern Player *D_003367B8[];
f32 D_00220DE8 = 10.0f;
f32 D_00220DEC = 10.0f;
f32 D_00220DF0 = 5.0f;

static __inline__ vu0_q sum_to(vu0_q v, vu0_q weight) {
    vu0_q sum;
    __asm__("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %2, %1z" : "=j"(sum) : "j"(v), "j"(weight));
    return sum;
}

static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ s32 is_linked(Player *player) {
    u8 linked = 0;
    if (player->f25CC != 0x9B && player->f2F28 != 0) {
        s32 on = player->f2F28->f4 != 0;
        linked = on;
    }
    return linked;
}

/* The link of the player closest to the item within its range, or -1; also the smallest distance and the one of the item's own player. */
s32 func_005400D0(Item *item, f32 *nearest, f32 *own) {
    f32 range = item->f18->f30;
    f32 range2;
    s32 best = -1;
    s32 i;

    if (item->f18->f30 == 0xFF) range = 1024.0f;
    range2 = range * range;
    *own = *nearest = range + 1.0f;
    for (i = 0; i < 10; i++) {
        Player *player = D_003367B8[i];
        if (player != 0) {
            f32 d2 = distance2(player->fA0, item->f18->f10);
            if (d2 < range2) {
                f32 root = sqrt_asm(d2);
                f32 d = root;
                if (player->f2F14 == 0 && (item->f18->fBE & 0x10)) {
                    d += D_00220DE8;
                } else if (player->f2F14 == 1 && (item->f18->fBE & 8)) {
                    d = root + D_00220DE8;
                }
                if (player->f25D4 == 0x14) d += D_00220DEC;
                if (player->f2EF4 != 0) d += D_00220DF0;
                if (range < d) d = range;
                if (i == item->f48) *own = d;
                if (d < *nearest) {
                    *nearest = d;
                    best = i;
                }
            }
        }
    }
    if ((u32)best < 10 && D_003367B8[best] != 0 && (u8)is_linked(D_003367B8[best])) best = D_003367B8[best]->f2F28->f0;
    else best = -1;
    return best;
}
