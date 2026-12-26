/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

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
    u8 pad0[0x2B8];
    Player *f2B8;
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
    vu0_q f10;
    u8 pad20[0xC0 - 0x20];
    vu0_q fC0[3];
    u8 padF0[0xF8 - 0xF0];
    f32 fF8;
} Ctx;

typedef struct {
    u8 pad0[0x2E0];
    Owner *vehicle;
    f32 f2E4;
    u8 pad2E8[0x2F3 - 0x2E8];
    u8 driver_view;
    u8 pad2F4[0x33C - 0x2F4];
    u8 f33C;
    u8 pad33D[0x390 - 0x33D];
    vu0_q camera_offset;
    Vec4 f3A0;
} WalkerGunVars;

extern u8 cameras[];
extern s32 current_level;
extern s32 current_mission;
extern void camera_scripted_start(s32, vu0_q, void *, s32, s32, s32);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);

/* Takes the active player of an object's owner, fixes the aim point and angles, and starts the shot on it; returns 1 without a player. */
s32 ridden_vehicle_start_passenger_shot(Ctx *ctx, WalkerGunVars *obj) {
    Player *player = obj->vehicle->f2B8;
    s32 idx;
    s32 type;
    Vec4 aim;
    vu0_q point;
    vu0_q *points;

    if (player != 0) {
        if (player->is_local != 0) {
        idx = player->methods->f4C(player);
        type = ((Ent *)(cameras + idx * 0x470))->f50->f86;
        if (type != 5 && type != 0x17 && type != 0x13) {
            obj->driver_view = idx;
            if (obj->f33C == (u8)idx) {
                obj->f33C = 0x40;
            }
            points = player->view_camera;
            point = points[0];
            aim.q = points[1];
            if ((current_level - 1) % 20 == 5 && current_mission == 4) {
                point = vu0_turn_point(vu0_pack(vu0_pair_const(0xC1200000, 0), vu0_pair_const(0x3F800000, 0x3F800000)), ctx->fC0, ctx->f10);
                aim.v.x = 0;
                aim.v.y = -0.08726646f;
                aim.v.z = ctx->fF8;
            }
            camera_scripted_start(obj->driver_view, point, &aim, 1, 0, 0);
            obj->camera_offset = vu0_sub_xyz(point, ctx->f10);
            obj->f3A0.q = aim.q;
            obj->f2E4 = obj->f3A0.v.z;
            camera_set_fov(obj->driver_view, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        }
        }
        return 0;
    }
    return 1;
}
