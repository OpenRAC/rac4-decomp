#include "common.h"
#include "names/level_01.h"
extern void func_L00_005B0038(void *, void *, void *);
extern s32 func_L00_005BC9B8(void *);
extern s32 func_L00_005DD4A0(void *);
extern s32 draw_callbacks;
extern void func_L01_00405BD0(void *);
/* Steps the timer at the start of the private data; while it runs, also steps the one at +4 and
   queues the distortion draw, and otherwise passes the moby to func_L00_005DD4A0, probably to
   remove it. */
void func_L01_00405B60(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (func_L00_005BC9B8(vars) == 0) {
        func_L00_005BC9B8(vars + 4);
        func_L00_005B0038(&draw_callbacks, func_L01_00405BD0, moby);
        return;
    }
    func_L00_005DD4A0(moby);
}
