#include "common.h"
#include "names/level_10.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, s32);
extern void path_ship_draw_flames_l10();
extern s32 draw_callbacks;

/* Counts down the timer at pvars+0x450 and, while it runs, the two counters at +0x452, then
   queues the ship's flame draw. */
void ship_flames_tick(s32 moby, u8 *vars) {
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
    func_L00_005B0038(&draw_callbacks, path_ship_draw_flames_l10, moby);
}
