/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_00.h"

typedef struct {
    vu0_q f0;
    u8 pad10[0x40];
    vu0_q f50;
    u8 pad60[0x70];
    f32 fD0;
    s32 fD4;
    f32 fD8;
    s32 fDC;
    s32 fE0;
    u8 fE4;
    u8 padE5[0x1];
    s16 fE6;
    u8 padE8[0xE];
    u8 fF6;
    u8 padF7[0x1];
    u8 fF8;
    u8 fF9;
    s16 fFA;
    f32 fFC;
    f32 f100;
    f32 f104;
    f32 f108;
    s16 f10C;
    u8 f10E;
    u8 pad10F[0x1];
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
} LookPoint;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    s32 f20;
    s32 f24;
    s32 f28;
    f32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
    s16 f3C;
    s16 f3E;
    u8 pad40[0x4];
    s32 f44;
    f32 f48;
    u8 pad4C[0x4];
    s32 f50;
    f32 f54;
    f32 f58;
} Arm;

typedef struct {
    vu0_q f0;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} Control;

typedef struct {
    s16 f0;
    s16 f2;
    f32 f4;
    f32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    f32 f34;
    f32 f38;
} View;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Stick;

typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    f32 f8;
    f32 fC;
    s32 f10;
} Approach;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    s16 f3A;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s16 f4C;
    s16 f4E;
} Sweep;

typedef struct {
    u8 pad00[0x2C8];
    f32 f2C8;
    u8 pad2CC[0xC];
    f32 f2D8;
    u8 pad2DC[0x470 - 0x2DC];
} Player;

typedef struct {
    s32 f0;
} Int;

typedef struct {
    u16 f0;
} Short;

typedef struct {
    f32 f0;
} Float;

typedef struct {
    vu0_q f0;
    u8 pad10[0x20];
    vu0_q f30;
    vu0_q f40;
    u8 pad50[0x20];
    u8 *f70;
    u8 pad74[0x9];
    u8 f7D;
    s16 f7E;
    u8 pad80[0x14];
    s32 f94;
    s32 f98;
} Camera;

extern Player D_00230380[];
extern f32 camera_arm_blend[2];
extern f32 D_L00_0021E350[2];
extern s32 D_L00_002221F8[2];
Int D_L00_0022207C = { 0 };
Int D_L00_00222080 = { 0 };
Int D_L00_00222078 = { 0x5A };
Float D_L00_0022206C = { 0.015f };
Float D_L00_00222070 = { 0.0125f };
Float D_L00_00222074 = { 0.2f };

void func_L00_0058C930(Camera *);
void func_L00_00589C88(Camera *);
void func_L00_0058C628(s32, s32);

/* Sets up the follow camera of a player: puts every block of its data to the defaults, then
   keeps the current camera position or snaps the camera onto its arm. */
void func_L00_0058CA30(Camera *camera) {
    vu0_q saved[3];
    vu0_q up, along, across;
    u8 *view;
    u8 *hero;
    u8 *follow, *base;
    LookPoint *point;
    Arm *arm;
    Control *control;
    View *look;
    Stick *stick;
    Approach *approach;
    Sweep *sweep;
    s32 player = camera->f94;

    view = (u8 *)&D_00230380[player];
    hero = view + 0x150;
    camera->f98 = 0;
    D_L00_0022207C.f0 = 0;
    D_L00_00222080.f0 = 0;
    point = (LookPoint *)(camera->f70 + 0x60);
    point->f0 = *(vu0_q *)(view + 0x190);
    point->fD0 = 1.5f;
    point->fE0 = *(s32 *)(hero + 0xF0);
    point->fE4 = 0;
    point->fE6 = 0;
    point->fF8 = 0;
    point->fF9 = 0;
    point->fF6 = 0;
    point->f10C = (D_L00_00222078.f0 * 5 + 2) / 6;
    point->f10E = 0;
    point->fFC = D_L00_0022206C.f0;
    point->f100 = D_L00_00222074.f0;
    point->f104 = D_L00_00222070.f0;
    point->f108 = D_L00_00222074.f0;
    point->fD4 = 0;
    point->fFA = 0;
    point->fDC = 0;
    point->fD8 = 0.005f;
    point->f110 = 0;
    point->f114 = 0;
    point->f118 = 0;
    point->f11C = 0;
    arm = (Arm *)(camera->f70 + 0x180);
    arm->f2C = 6.0f;
    arm->f30 = 2.0f;
    arm->f34 = 0;
    arm->f38 = 0;
    arm->f28 = 0;
    arm->f20 = 0;
    arm->f24 = 0;
    arm->f3C = 0;
    arm->f3E = 0;
    arm->f44 = 0;
    arm->f50 = 0;
    arm->f48 = 0.003f;
    arm->f54 = 0.003f;
    arm->f58 = arm->f2C;
    control = (Control *)camera->f70;
    control->f10 = 1;
    control->f12 = 0;
    control->f14 = 0;
    control->f16 = 0;
    camera_arm_blend[player] = 0.85f;
    follow = camera->f70;
    look = (View *)(follow + 0x20);
    look->f0 = 0;
    look->f1C = 0.005f;
    look->f20 = 0.2f;
    look->f10 = 0;
    look->fC = 0;
    look->f2 = 0;
    look->f14 = 0;
    look->f18 = 0;
    look->f28 = 0;
    look->f2C = 0;
    look->f30 = 0;
    look->f38 = look->f34 = 0.00041887906f;
    stick = (Stick *)(camera->f70 + 0x1E0);
    stick->f0 = 0;
    stick->f8 = 0;
    stick->f4 = 0;
    stick->fC = 0;
    stick->f10 = 0;
    stick->f14 = D_L00_0021E350[player];
    stick->f18 = 0.5235988f;
    stick->f1C = 0;
    stick->f20 = 0;
    stick->f24 = 0;
    approach = (Approach *)(camera->f70 + 0x260);
    approach->f0 = 0;
    approach->f10 = 0;
    approach->f4 = 0;
    approach->f6 = 0;
    approach->f8 = arm->f2C;
    approach->fC = 6.0f;
    base = camera->f70;
    sweep = (Sweep *)(base + 0x210);
    sweep->f34 = 0x683;
    sweep->f44 = 0.1f;
    sweep->f3C = 1.0f;
    sweep->f40 = 8.0f;
    sweep->f30 = 0;
    sweep->f3A = 0;
    sweep->f36 = 0;
    sweep->f38 = 0;
    sweep->f48 = D_L00_002221F8[player];
    sweep->f4C = 0;
    sweep->f4E = 0;
    qzero(base + 0x220);
    if (camera->f7D == 2) {
        func_L00_0058C930(camera);
        camera->f40 = camera->f0;
        if (*(s16 *)(*(u8 **)(view + 0x54) + 0x86) == 7 && *(s16 *)(hero + 0x120) == 0) {
            *(s16 *)(follow + 0x20) = 0;
        } else {
            look->f0 = 75;
            look->f24 = 0.013333334f;
        }
    } else {
        func_L00_00589C88(camera);
        func_L00_0058C628(player, 1);
    }
    arm->f0 = vu0_sub_xyz(camera->f30, point->f50);
    arm->f10 = arm->f0;
    control->f0 = camera->f30;
    sweep->f20 = camera->f30;
    up = *(vu0_q *)(hero + 0x80);
    along = vu0_sum_slot_xyz(vu0_mul(arm->f0, up), vu0_ones(), &saved[0]);
    saved[0] = along;
    along = vu0_scale_xyz(up, vu0_float_x(vu0_read_x(along)));
    across = vu0_sub_xyz(arm->f0, along);
    across = vu0_sum_xyz(vu0_mul(across, across), vu0_ones());
    across = vu0_sqrt(across, &saved[1]);
    sweep->f30 = arm->f2C - vu0_read_x(across);
    if (sweep->f30 < -0.1f) {
        sweep->f3A = 1;
    }
    look->f8 = arm->f30;
    look->f4 = point->fD0;
    camera->f7E = 0;
    if (*(u8 **)(view + 0x54) && *(s16 *)(*(u8 **)(view + 0x54) + 0x86) == 32) {
        ((Player *)((u8 *)D_00230380 + camera->f94 * 0x470))->f2D8 = 0.075f;
        ((Player *)((u8 *)D_00230380 + camera->f94 * 0x470))->f2C8 = 0.075f;
    }
}
