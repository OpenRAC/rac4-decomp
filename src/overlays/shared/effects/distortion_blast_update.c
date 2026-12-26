#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern void func_L00_005B0038(void *, void *, void *);
extern s32 func_L00_005BC9B8(void *);
extern s32 func_L00_005DD4A0(void *);
extern s32 draw_callbacks;
extern void distortion_blast_draw(void *);
/* Steps the timer at the start of the private data; while it runs, also steps the one at +4 and
   queues the distortion draw, and otherwise passes the moby to func_L00_005DD4A0, probably to
   remove it. */
void distortion_blast_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (func_L00_005BC9B8(vars) == 0) {
        func_L00_005BC9B8(vars + 4);
        func_L00_005B0038(&draw_callbacks, distortion_blast_draw, moby);
        return;
    }
    func_L00_005DD4A0(moby);
}
