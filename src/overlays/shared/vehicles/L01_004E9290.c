/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/level_01.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} PlayerVtbl;

struct Player {
    u8 pad0[0x14];
    PlayerVtbl *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *f2EFC;
};

typedef struct {
    u8 pad0[0x2BC];
    Player *f2BC;
} Owner;

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} EntMoby;

typedef struct {
    u8 pad0[0x50];
    EntMoby *f50;
    u8 pad54[0x470 - 0x54];
} Ent;

typedef union {
    vu0_q q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} Vec4;

typedef struct {
    u8 pad0[0x10];
    Vec4 f10;
} Ctx;

typedef struct {
    u8 pad0[0x2E0];
    Owner *f2E0;
    u8 pad2E4[0x2F3 - 0x2E4];
    u8 f2F3;
    u8 pad2F4[0x334 - 0x2F4];
    f32 f334;
    u8 pad338[0x33C - 0x338];
    u8 f33C;
    u8 pad33D[0x3B0 - 0x33D];
    vu0_q f3B0;
    vu0_q f3C0;
} Obj;

extern u8 cameras[];
extern s32 func_L01_004E93D8(void *context, const u8 *object);
extern void func_L01_004E9400(int arg0, void *arg1);
extern void func_L01_00520A98(s32, vu0_q, void *, s32, s32, s32);
extern void func_0043A118(s32, s32, s32, f32, f32, f32, f32);

/* Unless obj's slot byte is 0x40: hands off to func_L01_004E9400 when func_L01_004E93D8 says so; otherwise, for an active player whose
   entry is not in state 5, takes the player's index as the slot, starts func_L01_00520A98 on the player's point pair, stores the offset
   from ctx->f10 and the second point, and calls func_0043A118. */
void func_L01_004E9290(Ctx *ctx, Obj *obj)
{
    Player *player;
    s32 idx;
    vu0_q offset;

    if (obj->f33C == 0x40) {
        return;
    }
    if (func_L01_004E93D8(ctx, (const u8 *)obj) != 0) {
        func_L01_004E9400((int)ctx, obj);
        return;
    }
    player = obj->f2E0->f2BC;
    if (player->f266D == 0) {
        return;
    }
    idx = player->f14->f4C(player);
    if (((Ent *)(cameras + idx * 0x470))->f50->f86 == 5) {
        return;
    }
    obj->f33C = idx;
    if (obj->f2F3 == (u8)idx) {
        obj->f2F3 = 0x40;
    }
    func_L01_00520A98(obj->f33C, player->f2EFC[0], &player->f2EFC[1], 1, 0, 0);
    __asm__("vsub.xyz %0, %1, %2" : "=j"(offset) : "0"(player->f2EFC[0]), "j"(ctx->f10.q));
    obj->f3B0 = offset;
    obj->f3C0 = player->f2EFC[1];
    obj->f334 = ctx->f10.v.z;
    func_0043A118(obj->f33C, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
}
