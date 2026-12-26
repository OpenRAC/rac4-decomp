#include "common.h"
#include "names/pal/game.h"

extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_color(s32, s32);

/* Row callback of the results list: sets the label and value of the row and highlights it when
   selected. */
void results_menu_draw_row(s32 *a0, s32 *a1, s32 a2)
{
    s32 *p = a1 + 1;
    const char **table = *(const char ***)(a1 + 2);
    s32 value;

    value = ui_id_offset_pal(p, 2);
    gui_element_set_text(value, table[0]);
    value = ui_id_offset_pal(p, 3);
    gui_element_set_text(value, table[1]);
    if (a2 == a0[21]) {
        value = ui_id_offset_pal(p, 2);
        gui_element_set_color(value, 0x80D0D0D0);
        value = ui_id_offset_pal(p, 3);
        gui_element_set_color(value, 0x80D0D0D0);
    } else {
        value = ui_id_offset_pal(p, 2);
        gui_element_set_color(value, 0x80808080);
        value = ui_id_offset_pal(p, 3);
        gui_element_set_color(value, 0x80808080);
    }
}
