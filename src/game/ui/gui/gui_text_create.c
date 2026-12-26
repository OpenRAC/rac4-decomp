/* cflags: -G0 */
/* C adapted from rac3-decomp func_003E93A0 (NTSC-U func_003E9240, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 gui_page_add_text();
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
/* Adds a text element under the key to the current page and sets its string, color, size and
   position. Returns 1 only when every step succeeds. */
s32 gui_text_create(s32 key, s32 text, s32 color, f32 x, f32 y, f32 width, f32 height) {
    s32 added = gui_page_add_text(key);
    s32 ok = gui_element_set_text(key, text) != 0;
    s32 step_ok;
    if (!added) ok = 0;
    step_ok = gui_element_set_color(key, color) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_size(key, width, height) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_position(key, x, y) != 0;
    return ok & step_ok;
}
