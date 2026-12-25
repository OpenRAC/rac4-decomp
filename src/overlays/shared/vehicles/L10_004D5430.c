#include "common.h"

extern void func_L00_005B0038(void *, void *, s32);
extern void func_L10_004D4CF0();
extern s32 D_222698;

/* Counts down the timer at pvars+0x450 and, while it runs, the two counters at +0x452, then
   queues the ship's flame draw. */
void func_L10_004D5430(s32 moby, u8 *vars) {
    u8 *p;
    s32 i;

    if (vars[0x450] != 0) {
        vars[0x450]--;
        p = vars + 0x452;
        for (i = 0; i < 2; i++) {
            if (p[i] != 0) {
                p[i]--;
            }
        }
    }
    func_L00_005B0038(&D_222698, func_L10_004D4CF0, moby);
}
