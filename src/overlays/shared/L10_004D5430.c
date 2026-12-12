#include "common.h"

extern void func_L00_005B0038(void *, void *, s32);
extern void func_L10_004D4CF0();
extern s32 D_222698;

/* Count down the timer at arg1+0x450 and the two counters after it, then queue 004D4CF0 for arg0. */
void func_L10_004D5430(s32 arg0, u8 *arg1) {
    u8 *p;
    s32 i;

    if (arg1[0x450] != 0) {
        arg1[0x450]--;
        p = arg1 + 0x452;
        for (i = 0; i < 2; i++) {
            if (p[i] != 0) {
                p[i]--;
            }
        }
    }
    func_L00_005B0038(&D_222698, func_L10_004D4CF0, arg0);
}
