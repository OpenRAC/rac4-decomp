/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} PlayerVtbl;

struct Player {
    u8 pad0[0x14];
    PlayerVtbl *methods;
    u8 pad18[0x1A52 - 0x18];
    u16 f1A52;
    u8 pad1A54[0x266D - 0x1A54];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *view_camera;
    u8 pad2F00[0x10];
    s32 player_index;
};

typedef struct {
    u8 pad0[0x2B8];
    Player *f2B8;
    Player *f2BC;
} Owner;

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
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
    Vec4 fF0;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} View;

typedef struct {
    u8 pad0[0x48];
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[4];
    f32 f5C;
    u8 pad60[8];
    f32 f68;
    f32 f6C;
    u8 pad70[0xC];
    f32 f7C;
    u8 pad80[0xB4 - 0x80];
    f32 fB4;
    f32 fB8;
    u8 padBC[4];
    vu0_q fC0;
    vu0_q fD0;
    s16 fE0;
    s16 fE2;
    void (*fE4)(void);
    u8 padE8[0x120 - 0xE8];
    f32 f120;
    f32 f124;
    u8 pad128[4];
    s32 f12C;
    Player *f130;
    u8 pad134[4];
    s32 f138;
    u8 pad13C[0x24];
} CameraState;

typedef struct {
    u8 pad0[0x180];
    CameraState camera_state;
    Owner *vehicle;
    f32 f2E4;
    f32 f2E8;
    u8 pad2EC[5];
    u8 f2F1;
    u8 f2F2;
    u8 driver_view;
    u8 pad2F4[4];
    f32 f2F8;
    s32 f2FC;
    u8 pad300[8];
    s32 f308;
    u8 pad30C[4];
    s32 f310;
    s32 f314;
    u8 pad318[0x33C - 0x318];
    u8 f33C;
    u8 f33D;
    u8 pad33E[0x376 - 0x33E];
    u8 f376;
    u8 f377;
    s32 f378[6];
    vu0_q f390;
    Vec4 f3A0;
} WalkerGunVars;

extern View walker_driver_camera_back_vectors;
View *walker_driver_camera_backs = &walker_driver_camera_back_vectors;
extern s32 current_level;
extern struct {
    s32 value;
} multiplayer_match_mode;
extern s32 D_0021F218;
extern void camera_scripted_start(s32, vu0_q, void *, s32, s32, s32);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern vu0_q walker_get_gun_origin(void *);
extern void camera_state_reset(void *, vu0_q *, f32, f32, void *);
extern void aim_search_update(void);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void func_00474368(void *, s32, s32);

/* Sets a gun up for its player: takes over his slot and aim, or a default aim without one, prepares the shot, clears the targets and changes the state. */
void ridden_vehicle_start_driver_camera(Moby *moby, WalkerGunVars *obj) {
    Player *player = obj->vehicle->f2B8;
    Vec4 aim;
    vu0_q point;
    vu0_q *points;

    if (player != 0 && player->is_local != 0) {
        s32 slot = player->methods->f4C(player);

        obj->driver_view = slot;
        if (obj->f33C == (u8)slot) {
            obj->f33C = 0x40;
        }
        points = player->view_camera;
        point = points[0];
        aim.q = points[1];
        if ((current_level - 1) % 20 == 5 && D_0021F218 == 4) {
            point = vu0_turn_point(vu0_pack(vu0_pair_const(0xC1400000, 0), vu0_pair_const(0x40400000, 0x3F800000)), moby->basis, moby->f10.q);
            aim.v.x = 0;
            aim.v.y = 0.17453292f;
            aim.v.z = moby->fF0.v.z;
        }
        camera_scripted_start(obj->driver_view, point, &aim, 1, 0, 0);
        obj->f390 = vu0_sub_xyz(point, moby->f10.q);
        obj->f3A0.q = aim.q;
        obj->f2E4 = obj->f3A0.v.z;
        camera_set_fov(obj->driver_view, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
    } else {
        obj->driver_view = 0x7F;
        obj->f390 = vu0_turn(walker_driver_camera_backs->f10, moby->basis);
        obj->f3A0.q = moby->fF0.q;
        obj->f2E4 = obj->f2F8;
    }
    if (player != 0) {
        CameraState *shot = &obj->camera_state;
        vu0_q from;
        s32 team;

        from = walker_get_gun_origin(moby);
        camera_state_reset(shot, &from, obj->f2F8, 0.0f, moby);
        obj->camera_state.fB4 = 0.5235988f;
        obj->camera_state.fB8 = -0.5235988f;
        obj->camera_state.f120 = 75.0f;
        obj->camera_state.f68 *= 0.6f;
        obj->camera_state.f6C *= 0.6f;
        obj->camera_state.f48 *= 0.375f;
        obj->camera_state.f50 *= 0.375f;
        obj->camera_state.f4C *= 0.6f;
        obj->camera_state.f54 *= 0.6f;
        obj->camera_state.fE0 = 0;
        obj->camera_state.f124 = 0.0f;
        obj->camera_state.f5C = 0.0f;
        obj->camera_state.f7C = 0.13962634f;
        obj->camera_state.fE2 = player->f1A52;
        if (multiplayer_match_mode.value == 1) {
            obj->camera_state.fE4 = aim_search_update;
        }
        if (player->is_local != 0) {
            obj->camera_state.f12C = player->methods->f4C(player);
        } else {
            obj->camera_state.f12C = -1;
        }
        team = player->player_index;
        obj->camera_state.f130 = player;
        obj->camera_state.f138 = team;
        obj->camera_state.fD0 = 0;
        qzero_r(&obj->camera_state.fC0);
        sound_play_moby_pal(0, 0, moby);
    }
    obj->f2E8 = vu0_load_f(&moby->f10.v.z);
    obj->f2FC = 0;
    obj->f308 = 0;
    if (obj->vehicle->f2BC == 0) {
        s32 i;

        obj->f2F1 = 0;
        obj->f33D = 0;
        obj->f310 = 0;
        obj->f314 = 0;
        obj->f376 = 0;
        obj->f377 = 0;
        for (i = 0; i < 6; i++) {
            obj->f378[i] = 0;
        }
    }
    obj->f2F2 = 0x21;
    func_00474368(moby, 3, -1);
}
