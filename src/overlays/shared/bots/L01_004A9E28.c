#include "common.h"

typedef struct Type3 {
    char _p0[0xC];
    u8 fC;
} Type3;

typedef struct Type2 {
    char _p0[0x24];
    Type3 *f24;
    char _p28[0x2D];
    u8 f55;
    char _p56[0x68];
    u8 fBE;
} Type2;

typedef struct Type1 {
    char _p0[0x67C];
    u8 f67C;
    char _p67D[0x4B];
    Type2 *gun;
} Type1;

extern void func_L00_005E7538(void *, s32, f32);
extern void func_L01_004A3208(void *, u8, s32, s32);

/* Handles the events of an action on the bot's gun: clears bit 2 of its mode flags, then on
   events 0, 2 and 4 puts the gun into sequence 2, 0 or 1 when its class has at least three. */
s32 func_L01_004A9E28(void *moby, s32 event) {
    Type1 *vars;
    Type2 *gun;
    s32 sequence_count;

    vars = *(Type1 **)((char *)moby + 0xAC);
    gun = vars->gun;
    if (gun != 0) {
        gun->fBE &= 0xFB;
    }
    if (event == 0) {
        gun = vars->gun;
        if (gun != 0 && gun->f24 != 0) {
            sequence_count = gun->f24->fC;
            if (sequence_count >= 3) {
                gun->f55 |= 0x10;
                func_L00_005E7538(vars->gun, 2, 0.0f);
            }
        }
    } else if (event == 2) {
        func_L01_004A3208(moby, vars->f67C, 0, 0);
        gun = vars->gun;
        if (gun != 0 && gun->f24 != 0) {
            sequence_count = gun->f24->fC;
            if (sequence_count >= 3) {
                gun->f55 |= 0x10;
                func_L00_005E7538(vars->gun, 0, 0.0f);
            }
        }
    } else if (event == 4) {
        func_L01_004A3208(moby, vars->f67C, 0, 0);
        if (vars->gun != 0 && vars->gun->f24 != 0) {
            sequence_count = vars->gun->f24->fC;
            if (sequence_count >= 3) {
                func_L00_005E7538(vars->gun, 1, 0.0f);
            }
        }
    }
    return 1;
}
