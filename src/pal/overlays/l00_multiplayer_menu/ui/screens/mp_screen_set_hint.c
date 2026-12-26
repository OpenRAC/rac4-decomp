#include "pal/menu_handoff.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void ui_box_set_rect_from_element(s32 kind, s32 index, s32 source, s32 mode);
extern void ui_box_show(s32 kind, s32 index);
extern void ui_box_hide(s32 kind, s32 index);
extern void ui_box_set_corners(s32 kind, s32 index, s32 mode);

/* Shows help text `arg1` in the screen's frame slot, or clears it for -1; unchanged text is not
   set again. */
void mp_screen_set_hint(void *object, u32 source)
{
    PalMenuHandoffChild *selection = object;
    if ((u32)selection->f250 < 4U) {
        s32 kind = 4;
        if (selection->fA9 != 1) {
            kind = 0;
        }
        if (selection->f238 == source) {
            if (source != 0xFFFFFFFFU) {
                return;
            }
        }
        selection->f238 = source;
        if (source == 0xFFFFFFFFU) {
            ui_box_hide(kind, selection->f250);
        } else {
            ui_box_set_rect_from_element(kind, selection->f250, selection->f240 | source, 0);
            ui_box_set_corners(kind, selection->f250, 1);
            ui_box_show(kind, selection->f250);
        }
    }
}
