#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern s32 func_00154270(s32 arg0, s32 *arg1);
extern s32 func_00154390(s32, void *);
extern void func_001545D8(s32, void *, void *);
extern s32 func_00154C00(s32, void *);
extern s32 func_00154D20(s32 arg0);
extern void func_00154DE0(s32, void *);
extern s32 D_003B1720[];
extern s32 D_172160[];

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad[0xAC];
} Info;

s32 func_L00_00708258(void) {
    u8 sp0[0x20];
    u8 sp20[0x10];
    Info sp30;
    s32 i;

    func_0011A518(D_003B1720, 0, 0x18);
    if (D_172160[10] == -1) {
        if (func_00154C00(0, sp20) == 0) {
            func_00154270(0, &D_172160[10]);
        }
    } else if (func_00154390(D_172160[10], &sp30) == 0) {
        if (sp30.unk2 != 0) {
            func_001545D8(D_172160[10], &sp30, D_003B1720);
            for (i = sp30.unk2; i != 0; i--) {
            }
            func_00154DE0(D_172160[10], sp0);
        }
    } else {
        func_00154D20(D_172160[10]);
        D_172160[10] = -1;
    }
    return D_003B1720[0];
}
