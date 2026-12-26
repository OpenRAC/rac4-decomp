#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gui_clip_rect_intersect(void *, f32 *, f32 *, f32 *);
extern void gui_clip_store_rect(f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern void gui_clip_apply(void);

s32 gui_clip_depth = 0;

/* Replaces the current clip rectangle with the given one, limited to its parent when the stack
   is not empty, and applies it. */
void gui_clip_set(f32 left, f32 top, f32 right, f32 bottom) {
    f32 sp0 = left;
    f32 sp4 = top;
    f32 sp8 = right;
    f32 spC = bottom;

    if (gui_clip_depth > 0) {
        gui_clip_rect_intersect(&sp0, &sp4, &sp8, &spC);
    }
    gui_clip_store_rect(sp0, sp4, sp8, spC);
    gui_clip_apply();
}
