#include "common.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;

struct Type3 {
    s32 f0;
    s32 f4;
    s32 f8;
};

struct Type1 {
    u8 f0[0x34];
    u16 f34;
    u8 f36[0x62];
    s32 f98;
    u8 f9C[0x10];
    Type2 *fAC;
};

struct Type2 {
    u8 f0[0x50];
    s32 f50;
    u8 f54[0x29C];
    Type3 f2F0;
    u8 f2FC[0x14];
    s32 f310;
    u8 f314[0x34];
    Type1 *f348;
};

extern void func_L00_0066CCE8(void *, s32);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern s32 D_00220630;
extern s32 level_game_time[];

/* Hides the turret and its head, records the time of destruction, zeroes its health and enters
   state 7. */
void func_L01_004D2FD8(Type1 *moby) {
    Type2 *pvars = moby->fAC;
    Type3 *timer = &pvars->f2F0;

    moby->f98 = 0;
    moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
    func_L00_0066CCE8(moby, 1);
    if (pvars->f348 != 0) {
        pvars->f348->f34 |= 0x41;
        pvars->f348->f34 &= 0xEFFF;
        pvars->f348->f98 = 0;
        func_L00_0066CCE8(pvars->f348, 1);
    }
    timer->f4 = 1;
    timer->f8 = level_game_time[0];
    pvars->f310 = 0;
    pvars->f50 = 0;
    pvars->f2F0.f0 = D_00220630;
    func_L01_00591BD8((u8 *)moby, 7, -1);
}
