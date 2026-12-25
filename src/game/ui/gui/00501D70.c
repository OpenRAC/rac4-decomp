#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_00501B48(void *, f32 *, f32 *, f32 *);
extern void func_00501BA0(f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern void gui_clip_apply(void);

s32 gui_clip_depth = 0;

/* Replaces the current clip rectangle with the given one, limited to its parent when the stack
   is not empty, and applies it. */
void func_00501D70(f32 left, f32 top, f32 right, f32 bottom) {
    f32 sp0 = left;
    f32 sp4 = top;
    f32 sp8 = right;
    f32 spC = bottom;

    if (gui_clip_depth > 0) {
        func_00501B48(&sp0, &sp4, &sp8, &spC);
    }
    func_00501BA0(sp0, sp4, sp8, spC);
    gui_clip_apply();
}
