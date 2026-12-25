#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

// Looks up the table entry D_003D2738[arg0], runs it through `ui_id_offset` together with
// the global `item_select_gui`, and passes the result on to `gui_element_set_color` with the colour 0x80808080.
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_color(s32, s32);
extern s32 item_select_gui;
extern s32 D_003D2738[];

/* Sets the icon widget of one item entry to plain gray 0x80808080, removing any highlight. */
void func_004CC100(s32 item) {
    gui_element_set_color(ui_id_offset(&item_select_gui, D_003D2738[item]), 0x80808080);
}
