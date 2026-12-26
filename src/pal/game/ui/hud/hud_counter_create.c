#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 D_00221790;
extern s32 hud_counter_states[];
extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern s32 gui_set_page_root(s32, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_alpha_pal(s32, f32);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void text_format_signed_number(s32, s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_element_set_shadow(s32, s32);

/* Builds the current player's counter layout (gui context slot 5) and fills its texts, icon and
   multiplier readout from the player's record. */
void hud_counter_create(void) {
    s32 index = gui_context_current_pal();
    s32 record = index * 0x50 + (s32)hud_counter_states;
    s32 first = record + 8;
    s32 second = record + 0x18;

    gui_layout_instantiate(&D_00221790, 6, -1);
    gui_set_page_root(5, D_00221790);
    gui_element_set_text(ui_id_offset_pal(&D_00221790, 5), (const char *)(record + 0x48));
    gui_element_set_alpha_pal(ui_id_offset_pal(&D_00221790, 5), *(f32 *)(record + 0x40));
    gui_element_set_color(ui_id_offset_pal(&D_00221790, 5), 0x8020F0F0);
    gui_element_set_size(ui_id_offset_pal(&D_00221790, 5), 0.9f, 1.199997f);
    gui_element_set_text(ui_id_offset_pal(&D_00221790, 3), (const char *)first);
    text_format_signed_number(first, *(s32 *)(record + 0x2C), 0);
    gui_element_set_text(ui_id_offset_pal(&D_00221790, 4), (const char *)second);
    gui_element_set_alpha_pal(ui_id_offset_pal(&D_00221790, 4), (f32)*(s32 *)(record + 0x34) / 5.0f);
    text_format_signed_number(second, *(s32 *)(record + 0x30), 1);
    gui_element_set_image_index(ui_id_offset_pal(&D_00221790, 2), 0x7534);
    gui_element_set_shadow(ui_id_offset_pal(&D_00221790, 2), 1);
}
