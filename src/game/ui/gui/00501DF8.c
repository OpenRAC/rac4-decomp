#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 gui_clip_depth = 0;

extern void gui_clip_apply(void);

/* Decrements the counter `gui_clip_depth` and then calls `gui_clip_apply`. */
void func_00501DF8(void) {
    gui_clip_depth = gui_clip_depth - 1;
    gui_clip_apply();
}
