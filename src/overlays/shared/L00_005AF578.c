#include "common.h"

extern void func_L00_005C4BB0(s32);
extern s32 func_L00_0061F220(s32);
extern void func_L00_005AECE8(s32);
extern void func_L00_005AF8B8(s32);
extern void func_L00_00679210(s32, u64, s32);
extern void func_L00_0061E310(s32);
extern void func_L00_005AF9E8(void);

extern s32 D_00222188;

/* Sets the bits at D_00222188 to 0x7F, adds 0x80 when func_L00_0061F220 returns 3, runs
   func_L00_005AECE8, and in that same case also draws the extra pass. */
void func_L00_005AF578(void) {
    func_L00_005C4BB0(0);
    D_00222188 = 0x7F;
    if (func_L00_0061F220(0) == 3) {
        D_00222188 |= 0x80;
    }
    func_L00_005AECE8(0);
    if (func_L00_0061F220(0) == 3) {
        func_L00_005AF8B8(0);
        func_L00_00679210(0x47, 0x33001, 0);
        func_L00_0061E310(4);
        func_L00_005AF9E8();
    }
}
