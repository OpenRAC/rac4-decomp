#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 D_00381550[];
extern f32 D_00381580[];
extern s32 func_L00_0061E468(void);
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern s32 gui_element_get_position_level(s32, f32 *, f32 *);
extern s32 func_L00_0069BED8(s32, f32, f32);

/* Positions the command menu's root and label elements for the player's screen; does nothing
   when the screen mode query returns 2. */
void func_L41_0040E150(s32 context) {
    s32 idx = func_L00_0061E468();

    if (idx != 2) {
        f32 position[2];
        s32 previous_context;
        idx = idx * 4;
        previous_context = gui_context_current();
        gui_context_select(context);
        gui_element_get_position_level(*(s32 *)((u8 *)D_00381550 + idx), &position[0], &position[1]);
        func_L00_0069BED8(*(s32 *)((u8 *)D_00381550 + idx), position[0], 0.0f);
        func_L00_0069BED8(0xA0001, 0.15f, *(f32 *)((u8 *)D_00381580 + idx) + 0.055f);
        gui_context_select(previous_context);
    }
}
