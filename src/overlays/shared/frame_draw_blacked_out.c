#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void view_draw_frame(s32);
extern void func_L00_005B0ED8(s32, s32, s32, s32);
extern void func_L00_005C4BB0(s32);
extern s32 frame_draw_layer_mask;

// Reset sequence ending in the +0xF0 setting.
void frame_draw_blacked_out(void) {
    func_L00_005C4BB0(0);
    func_L00_005B0ED8(0, 0, 0, 0x80);
    frame_draw_layer_mask = 0xF0;
    view_draw_frame(0);
}
