#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Cls;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
} Sub;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Timer;

typedef struct {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x298];
    Timer t2F0;
    u8 pad2FC[0x14];
    s32 f310;
    s32 f314;
    u8 pad318[0x24];
    s32 f33C;
    u8 pad340[8];
    Sub *f348;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Cls *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[7];
    u16 f34;
    u8 pad36[0x12];
    f32 f48;
    u8 pad4C[0x4C];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xC];
    u16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Game;

extern void func_L01_00626818(void *, s32);
extern s32 func_L01_004D2B58(s32);
extern void func_L01_004D2B68(s32);
extern void func_L01_004D2B78(Moby *);
extern void func_L01_00591940(void *, s32, f32);
extern void func_L01_00591BD8(void *, s32, s32);
extern Game D_172160;
extern s32 D_00220630;
extern s32 game_frame_count;
extern s32 moby_array;

/* Brings a turret back: restores visibility, collision, health and timers, hides its head,
   updates the linked object's state, restarts its animation and, for classes 0x2555 and 0x2556,
   resets its aim. */
void func_L01_004D2D00(Moby *moby) {
    Cls *class_data;
    Vars *pvars;
    Timer *timer;

    class_data = moby->f24;
    pvars = moby->fAC;
    moby->f34 &= 0xFFBE;
    moby->f34 |= class_data->f44 & 0x1000;
    moby->f98 = class_data->f10;
    timer = &pvars->t2F0;
    if (pvars->f348 != 0) {
        pvars->f348->f34 |= 0x41;
        pvars->f348->f34 &= 0xEFFF;
        pvars->f348->f98 = 0;
        func_L01_00626818(pvars->f348, 1);
    }
    moby->f2C = 0xFF;
    timer->f4 = 0;
    timer->f8 = D_172160.f218;
    *(s32 *)((u8 *)pvars + 0x2F0) = D_00220630;
    *(s32 *)((u8 *)pvars + 0x310) = 0;
    *(f32 *)((u8 *)pvars + 0x50) = *(s32 *)((u8 *)pvars + 0x54);
    *(s32 *)((u8 *)pvars + 0x314) = game_frame_count + 0x3C;
    if (pvars->f33C >= 0 && func_L01_004D2B58(moby_array + (pvars->f33C << 8)) == 0) {
        func_L01_004D2B68(moby_array + (pvars->f33C << 8));
    }
    func_L01_00591940(moby, 0, 0.0f);
    moby->f48 = 1.0f;
    if (moby->f20 != 0) {
        func_L01_00591BD8(moby, 1, -1);
    }
    if (moby->fBC == 0x2555 || moby->fBC == 0x2556) {
        func_L01_004D2B78(moby);
    }
}
