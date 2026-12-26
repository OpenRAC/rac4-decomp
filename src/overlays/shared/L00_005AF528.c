#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void view_draw_frame(s32 arg0);
extern s32 frame_draw_layer_mask;

// Set a global and call a function
void func_L00_005AF528(void) {
    frame_draw_layer_mask = 0x100FF;
    view_draw_frame(0);
}
