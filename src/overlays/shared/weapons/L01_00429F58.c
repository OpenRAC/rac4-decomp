/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-gcse -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"

typedef struct {
    s32 types[6];
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 pad24[0x5C - 0x24];
} ShotKind;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x10];
    f32 f30;
    u8 pad34[0x4A - 0x34];
    u8 f4A;
    u8 f4B;
} Shot;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x11];
    s16 f32;
    u8 pad34[0xAC - 0x34];
    Shot *fAC;
} Moby;

extern ShotKind D_003A6090[];
extern vu0_q camera_position;
extern u8 draw_camera;
extern s32 func_L01_0055AAA8(void *, vu0_q, vu0_q, f32, f32);
extern void func_L01_004292E8(Shot *, ShotKind *, vu0_q, vu0_q);
extern void func_L01_00429930(Shot *, ShotKind *, vu0_q, vu0_q, vu0_q);
extern void func_L01_00429CB8(Shot *, ShotKind *, vu0_q, vu0_q, vu0_q);

#define MAXF(a, b) ((a) > (b) ? (a) : (b))

/* While the shot's ray from the moby hits something, spawn each of the three effects its kind lists. */
void func_L01_00429F58(Moby *moby) {
    Shot *shot = moby->fAC;
    ShotKind *kind;
    vu0_q direction;
    vu0_q side;
    vu0_q at;
    f32 radius;
    s32 i;

    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD && shot != 0) {
        kind = &D_003A6090[shot->f4B];
        radius = MAXF(MAXF(kind->f20, kind->f1C), kind->f18) + 0.25f;
        if (shot->f4A != 0) {
            direction = shot->f10;
            direction = vu0_sub_xyz(direction, moby->f10);
            at = moby->f10;
        } else {
            direction = vu0_resize_copy(shot->f0, shot->f30);
            at = moby->f10;
        }
        at = vu0_add_xyz(at, direction);
        if (func_L01_0055AAA8(&draw_camera, at, moby->f10, moby->f32, radius) != -1) {
            side = moby->f10;
            side = vu0_sub_xyz(side, camera_position);
            side = vu0_cross_xyz(side, direction, side);
            for (i = 0; i < 3; i++) {
                switch (kind->types[i]) {
                case 1:
                    func_L01_004292E8(shot, kind, moby->f10, direction);
                    break;
                case 2:
                    func_L01_00429930(shot, kind, moby->f10, direction, side);
                    break;
                case 3:
                    func_L01_00429CB8(shot, kind, moby->f10, direction, side);
                    break;
                }
            }
        }
    }
}
