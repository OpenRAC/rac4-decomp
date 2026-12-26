/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 title_element_id;
    s32 fC;
    s32 f10;
} OptionsTab;

extern s32 libc_sprintf(void *arg0, void *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_player_get_anim_frame(s32);
extern s32 ui_palette_get_color(s32, s32);
extern s32 gui_page_add_text(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_layout_instantiate(s32 *group, s32 type, s32 owner);
extern void gui_context_set_anim_frame(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_alignment_by_id(s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_corner_colors(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_context_current(void);
extern s32 gui_set_page_root(s32 index, s32 handle);
extern s32 gui_group_append_element(u32, s32);

extern s32 options_menu_page;
extern OptionsTab options_menu_tabs[];
extern u8 game_settings[];
extern f32 options_menu_item_positions[][2];
extern char options_menu_prompt_format[];
extern char options_menu_prompt_text[];

/* Creates the options page: tab titles, gradient and text elements, and the 13 labels placed and
   scaled by the language or video setting at +0xBD of `game_settings`. */
void options_menu_build(void)
{
    s32 a;
    s32 b;
    s32 i;
    s32 element;
    s32 s;
    s32 player;
    char *text_buffer;
    char *format;
    f32 scale;

    player = gui_context_current();
    gui_layout_instantiate(&options_menu_page, 0x21, -1);
    gui_set_page_root(0xF, options_menu_page);
    gui_context_set_anim_frame(&options_menu_page, -1, ui_player_get_anim_frame(player));
    gui_element_set_text(ui_id_offset(&options_menu_page, options_menu_tabs[0].title_element_id), text_get(0x15E3));
    gui_element_set_text(ui_id_offset(&options_menu_page, options_menu_tabs[1].title_element_id), text_get(0x2373));
    gui_element_set_text(ui_id_offset(&options_menu_page, options_menu_tabs[2].title_element_id), text_get(0x2374));
    gui_element_set_text(ui_id_offset(&options_menu_page, options_menu_tabs[3].title_element_id), text_get(0x2F1E));
    gui_element_set_text(ui_id_offset(&options_menu_page, options_menu_tabs[4].title_element_id), text_get(0x18F));
    gui_element_set_text(ui_id_offset(&options_menu_page, options_menu_tabs[5].title_element_id), text_get(0x507));
    a = ui_palette_get_color(1, 0);
    b = ui_palette_get_color(1, 2);
    gui_element_set_corner_colors(ui_id_offset(&options_menu_page, 0x17), b, a, b, a);
    text_buffer = options_menu_prompt_text;
    format = options_menu_prompt_format;
    s = text_get(0x234F);
    libc_sprintf(text_buffer, format, s, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&options_menu_page, 0x13), (s32)text_buffer);
    gui_element_set_text(ui_id_offset(&options_menu_page, 0x14), text_get(0x112));
    for (i = 0; i < 13; i++) {
        element = ui_id_offset(&options_menu_page, i + 0xB4);
        gui_page_add_text(element);
        gui_element_set_position(element, options_menu_item_positions[i][0], options_menu_item_positions[i][1]);
        switch (game_settings[0xBD]) {
        case 2:
            scale = 0.8f;
            break;
        case 3:
            scale = 0.8f;
            break;
        case 4:
            scale = 1.0f;
            break;
        case 5:
            scale = 1.0f;
            break;
        default:
            scale = 1.0f;
            break;
        }
        gui_element_set_size(element, scale, scale);
        gui_element_set_shadow(element, 1);
        if (i < 5) {
            gui_element_set_alignment_by_id(element, 2, 3);
        } else {
            gui_element_set_alignment_by_id(element, 1, 3);
        }
        gui_element_set_visible(element, 1);
        gui_element_set_color(element, 0x80D0D0D0);
        gui_group_append_element(options_menu_page, element);
    }
}
