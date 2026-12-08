#include "common.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    u8 pad8[0x14];
} Type1;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[3];
} Type2;

extern Type1 D_00308560[];
extern Type2 D_003D18B8[];
extern s32 D_0021EE54;
extern u8 *D_L00_0021E070;

extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern s32 func_00512748(u8 *arg0);

/* Returns 0 if entry arg0 of D_00308560 is -1 or its D_003D18B8 record lacks bit 0x10, 1 unless D_0021EE54 and byte 0x1A9 of D_L00_0021E070 are both 1, else id 0x13/id 2 per the +4 word and object word 0x2EE8. */
s64 func_004AD538(s32 arg0) {
    s64 mode;
    s64 ret;
    s32 byte1A9;
    u8 *hero;

    if (D_00308560[arg0].f0 == -1 || !((D_003D18B8 + D_00308560[arg0].f0)->fC & 0x10)) {
        return 0;
    }
    mode = D_0021EE54;
    if (mode != 1) {
        return 1;
    }
    byte1A9 = D_L00_0021E070[0x1A9];
    hero = func_00510BE8(func_00505B20());
    if (byte1A9 == mode) {
        ret = 0;
        if (*(s32 *)(hero + 0x2EE8) != 0) {
            if (D_00308560[arg0].f4 == func_00512748(hero)) {
                s32 t = D_00308560[arg0].f0 == 0x13;
                ret = t;
            }
        } else {
            if (D_00308560[arg0].f4 != func_00512748(hero)) {
                s32 t = D_00308560[arg0].f0 == 2;
                ret = t;
            }
        }
        return ret;
    }
    return 1;
}
