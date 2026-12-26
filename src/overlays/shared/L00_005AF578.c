#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_005C4BB0(s32);
extern s32 func_L00_0061F220(s32);
extern void view_draw_frame(s32);
extern void func_L00_005AF8B8(s32);
extern void func_L00_00679210(s32, u64, s32);
extern void func_L00_0061E310(s32);
extern void func_L00_005AF9E8(void);

extern s32 frame_draw_layer_mask;

/* Sets the bits at `frame_draw_layer_mask` to 0x7F, adds 0x80 when func_L00_0061F220 returns 3, runs
   `view_draw_frame`, and in that same case also draws the extra pass. */
void func_L00_005AF578(void) {
    func_L00_005C4BB0(0);
    frame_draw_layer_mask = 0x7F;
    if (func_L00_0061F220(0) == 3) {
        frame_draw_layer_mask |= 0x80;
    }
    view_draw_frame(0);
    if (func_L00_0061F220(0) == 3) {
        func_L00_005AF8B8(0);
        func_L00_00679210(0x47, 0x33001, 0);
        func_L00_0061E310(4);
        func_L00_005AF9E8();
    }
}
