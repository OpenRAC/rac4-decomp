#include "pal/menu_context.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 x;
    f32 y;
} Position;
extern const Position controls_page_label_positions[];
extern s32 gui_page_add_text(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_alignment_by_id_pal(s32, s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_group_append_element(s32, s32);

void controls_page_add_labels(void)
{
    s32 i;
    const Position *position = controls_page_label_positions;

    for (i = 0; i < 13; i++, position++) {
        s32 handle = ui_id_offset(&controls_page, i + 0xB4);

        gui_page_add_text(handle);
        gui_element_set_position(handle, position->x, position->y);
        gui_element_set_size(handle, 0.8f, 0.8f);
        gui_element_set_shadow(handle, 1);
        gui_element_set_visible(handle, 1);
        gui_element_set_alignment_by_id_pal(handle, 1 + (i <= 4), 3);
        gui_element_set_color(handle, 0x80D0D0D0);
        gui_group_append_element(controls_page, handle);
    }
}
