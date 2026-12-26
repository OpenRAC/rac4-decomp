#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_page_add_text();
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_size(u32, f32, f32);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern f32 controls_page_label_positions[];
extern s32 controls_page;

/* Creates 13 objects at the positions in `controls_page_label_positions` and registers them. */
void controls_page_add_labels(void) {
    s32 i;
    f32 *pos;
    s32 h;

    i = 0;
    pos = controls_page_label_positions;
    do {
        h = ui_id_offset(&controls_page, i + 0xB4);
        gui_page_add_text(h);
        gui_element_set_position(h, pos[0], pos[1]);
        pos += 2;
        gui_element_set_size(h, 0.8f, 0.8f);
        gui_element_set_shadow(h, 1);
        gui_element_set_visible(h, 1);
        gui_element_set_alignment_by_id(h, (i <= 4 ? 2 : 1), 3);
        gui_element_set_color(h, 0x80D0D0D0);
        gui_group_append_element(controls_page, h);
        i++;
    } while (i < 13);
}
