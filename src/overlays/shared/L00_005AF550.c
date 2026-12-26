#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Declare the external function and global */
extern void view_draw_frame(s32);
extern s32 frame_draw_layer_mask;

/* Set value and call function */
void func_L00_005AF550(void) {
    frame_draw_layer_mask = 0x50;
    view_draw_frame(0);
}
