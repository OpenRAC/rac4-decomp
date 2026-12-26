/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E7358 (NTSC-U func_003E7210, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern void gui_id_base_reset(void *);
/* Stores a screen's five callbacks (start, stop, update, pre-draw, post-draw), resets its state
   and returns it. */
s32 gui_screen_init(s32 *screen, s32 on_start, s32 on_stop, s32 on_update, s32 on_pre_draw, s32 on_post_draw) {
    screen[1] = on_start;
    screen[2] = on_stop;
    screen[3] = on_update;
    screen[4] = on_pre_draw;
    screen[5] = on_post_draw;
    gui_id_base_reset(screen);
    return (s32)screen;
}
