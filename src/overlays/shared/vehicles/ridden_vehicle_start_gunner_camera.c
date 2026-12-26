/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} PlayerVtbl;

struct Player {
    u8 pad0[0x14];
    PlayerVtbl *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *view_camera;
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
    Owner *vehicle;
    u8 pad2E4[0x2F3 - 0x2E4];
    u8 driver_view;
    u8 pad2F4[0x334 - 0x2F4];
    f32 f334;
    u8 pad338[0x33C - 0x338];
    u8 gunner_view;
    u8 pad33D[0x3B0 - 0x33D];
    vu0_q f3B0;
    vu0_q f3C0;
} WalkerGunVars;

extern u8 cameras[];
extern s32 ridden_vehicle_gunner_left(void *context, const u8 *object);
extern void ridden_vehicle_end_gunner_camera(int arg0, void *arg1);
extern void camera_scripted_start(s32, vu0_q, void *, s32, s32, s32);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);

/* Unless obj's slot byte is 0x40: hands off to `ridden_vehicle_end_gunner_camera` when `ridden_vehicle_gunner_left` says so; otherwise, for an active player whose
   entry is not in state 5, takes the player's index as the slot, starts `camera_scripted_start` on the player's point pair, stores the offset
   from ctx->f10 and the second point, and calls `camera_set_fov`. */
void ridden_vehicle_start_gunner_camera(Ctx *ctx, WalkerGunVars *obj)
{
    Player *player;
    s32 idx;
    vu0_q offset;

    if (obj->gunner_view == 0x40) {
        return;
    }
    if (ridden_vehicle_gunner_left(ctx, (const u8 *)obj) != 0) {
        ridden_vehicle_end_gunner_camera((int)ctx, obj);
        return;
    }
    player = obj->vehicle->f2BC;
    if (player->is_local == 0) {
        return;
    }
    idx = player->methods->f4C(player);
    if (((Ent *)(cameras + idx * 0x470))->f50->f86 == 5) {
        return;
    }
    obj->gunner_view = idx;
    if (obj->driver_view == (u8)idx) {
        obj->driver_view = 0x40;
    }
    camera_scripted_start(obj->gunner_view, player->view_camera[0], &player->view_camera[1], 1, 0, 0);
    __asm__("vsub.xyz %0, %1, %2" : "=j"(offset) : "0"(player->view_camera[0]), "j"(ctx->f10.q));
    obj->f3B0 = offset;
    obj->f3C0 = player->view_camera[1];
    obj->f334 = ctx->f10.v.z;
    camera_set_fov(obj->gunner_view, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
}
