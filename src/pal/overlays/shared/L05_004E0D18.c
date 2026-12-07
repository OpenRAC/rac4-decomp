#include "common.h"

typedef struct {
    u8 pad0[0xA0];
    u8 xA0[0x10];
    u8 xB0[0x10];
    u8 padC0[0x25CC - 0xC0];
    s32 x25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 x25D4;
} Player;

typedef struct {
    u8 pad0[0x140];
    Player *x140;
    u8 pad144[0x268 - 0x144];
    f32 x268;
    u8 pad26C[0x270 - 0x26C];
    s16 x270;
    u8 pad272[0x27C - 0x272];
    s32 x27C;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
} Moby;

extern void func_0043A710(s32, s32, s32, f32, f32, f32, f32);
extern void func_00420B10(s32, s32);
extern void func_00520F80(Player *, u8 *, u8 *, s32, s32, s32, s32, s32);

// Zeroes vars x268; if x270 is set, clears it and calls func_0043A710 on x27C; calls func_00420B10(x27C, 0); if x140 is set, calls func_00520F80 on it unless its x25D4 is 0x14, then clears x140.
void func_L05_004E0D18(Moby *moby) {
    Vars *v = moby->xAC;
    Player *p;

    v->x268 = 0.0f;
    if (v->x270 != 0) {
        v->x270 = 0;
        func_0043A710(v->x27C, 0, 0, 1.1100293f, 0.005f, 0.2f, v->x268);
    }
    func_00420B10(v->x27C, 0);
    p = v->x140;
    if (p != NULL) {
        if (p->x25D4 != 0x14) {
            func_00520F80(p, p->xA0, p->xB0, p->x25CC, 0, 1, 0, 1);
        }
        v->x140 = NULL;
    }
}
