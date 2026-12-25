/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x54];
    s32 f94;
} Cam;

typedef struct {
    u8 pad0[0xC0];
    vu0_q axes[3];
} Moby;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} Progress;

typedef struct {
    u8 f0[0xC];
    s32 fC;
    f32 f10;
    s32 f14;
    u8 pad18[8];
} Rate;

typedef struct {
    s16 f0;
    u8 f2;
    u8 f3;
    u8 pad4[0xC];
    Progress f10;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    Rate f70;
    u8 pad90[0x20];
    vu0_q fB0;
    vu0_q fC0;
    vu0_q fD0;
} Blend;

typedef struct {
    u8 pad0[0x50];
    Cam *f50;
    u8 pad54[0x1EC];
    Moby *f240;
    u8 pad244[0x6C];
    Blend f2B0;
    u8 pad390[0xE0];
} Player;

typedef struct {
    vu0_q q;
} Vector;

extern Player cameras[];
extern void func_004FDE18(vu0_q *, Cam *);
extern void camera_get_orbit_angles(void *, vu0_q *, void *, vu0_q *, vu0_q *, vu0_q *);
extern void func_0043B4B8(s32);
extern void func_0043B648(s32);
extern void func_0043B698(s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Starts a camera's blend: a new one takes the camera's pose as the target of its mode, a running one that changes its mode converts the stored pose. */
void func_0043B6D0(Cam *cam) {
    s32 index = cam->f94;
    Player *player = &cameras[index];
    Blend *blend = &player->f2B0;

    if (blend->f0 == 1) {
        if (blend->f3 == 0) {
            player->f2B0.f50 = cam->f30;
            func_004FDE18(&player->f2B0.f60, cam);
        } else if (blend->f3 == 2) {
            player->f2B0.fC0 = cam->f30;
            func_004FDE18(&player->f2B0.fD0, cam);
            func_0043B4B8(index);
        } else {
            Vector side, up, front;

            side.q = unit_of(player->f240->axes[0]);
            up.q = unit_of(player->f240->axes[1]);
            front.q = unit_of(player->f240->axes[2]);
            camera_get_orbit_angles(&blend->f70, &cam->f30, &player->f50->f30, &side.q, &up.q, &front.q);
            func_004FDE18(&blend->fB0, cam);
            blend->fD0 = blend->fB0;
        }
    } else {
        if (blend->f3 == 2) {
            func_0043B648(index);
            func_0043B4B8(index);
        } else if (blend->f3 == 1) {
            func_0043B648(index);
            player->f2B0.fB0 = player->f2B0.fD0;
        } else if (blend->f3 == 0) {
            func_0043B698(index);
        }
    }
    blend->f0 = 3;
    blend->f2 = blend->f3;
    if (blend->f3 == 0) {
        Progress *progress = &blend->f10;

        progress->f10 = progress->f1C;
        progress->f14 = progress->f18;
        progress->f1C = 0.0f;
        blend->f40 = blend->f50;
        blend->f10.f0 = progress->fC;
        progress->fC = 0.0f;
        progress->f4 = progress->f8;
        blend->f30 = blend->f60;
    } else {
        Rate *rate = &blend->f70;

        rate->f14++;
        rate->fC = rate->f14;
        rate->f10 = 1.0f / rate->fC;
    }
}
