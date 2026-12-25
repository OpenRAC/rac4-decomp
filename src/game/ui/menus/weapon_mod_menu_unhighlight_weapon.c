#include "common.h"
#include "names/game.h"

/* Looks up the record for the current owner in D_30B7F8, takes a value from D_003D2180 and D_221880, and passes the results to `gui_element_set_color`. */
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern u32 func_004C2EE0(s32 a0, s32 a1);
extern void gui_element_set_color(s32, s32);
extern s32 gui_context_current(void);
typedef struct { s32 f0; s32 f4; s32 f8; } Type2;
typedef struct { u8 pad[0xC]; s32 fC; u8 pad2[0x74 - 0x10]; } Type1;
extern Type2 D_003D2180[];
extern s32 D_221880[];
extern Type1 D_30B7F8[];

/* Gives the selected weapon slot widget its unhighlighted color. */
void weapon_mod_menu_unhighlight_weapon(void) {
    s32 widget;
    s32 slot;

    slot = D_30B7F8[gui_context_current()].fC;
    widget = ui_id_offset(D_221880, D_003D2180[slot].f0);
    gui_element_set_color(widget, func_004C2EE0(slot, 0));
}
