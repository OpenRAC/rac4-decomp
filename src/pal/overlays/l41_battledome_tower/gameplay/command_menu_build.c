/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* Strong table definition in L41_0040F068.c. */
s32 command_menu_button_widget_offsets_l41[4] __attribute__((weak)) = {6, 9, 8, 7};

extern s32 *hero_count_ptr;
extern s32 command_menu_layout_ids[];
extern s32 command_menu_root_ids_l41[];
extern f32 command_menu_label_heights_l41[];
extern f32 command_menu_press_label_scales_l41[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
/* PAL wrappers forward the slot index and widget group in a0. */
extern s32 func_L00_005C9620(s32);
extern void func_L00_006A8F98(s32);
extern u32 bio_get_socket_method(void);
extern s32 gui_layout_build_screen(s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_group_append_element(s32, u32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 gui_page_add_text(u32);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);
extern s32 gui_element_set_scale_level(s32, f32, f32);
extern s32 gui_element_set_color_level(s32, u32);
extern s32 gui_element_get_alignment_level(s32, s32, s32);
extern s32 gui_set_page_root_ntsc(s32, s32);
extern void command_menu_show_button(s32, s32);

/* Builds the player's slot widgets in group 0xA0000 and the 0xA0001 label, then refreshes the four entries. */
void command_menu_build(s32 arg0)
{
    s32 saved;
    s32 index;
    s32 i;
    s32 j;

    saved = gui_context_current();
    gui_context_select(arg0);
    index = func_L00_005C9620(arg0);
    if (*hero_count_ptr >= 2 || index < 0) {
        index = 3;
    }
    func_L00_006A8F98(0xA0000);
    gui_layout_build_screen(bio_get_socket_method(), 0, command_menu_layout_ids[index], 1, 0, command_menu_root_ids_l41[index]);
    gui_element_set_visible(command_menu_root_ids_l41[index], 0);
    gui_group_append_element(0xA0000, command_menu_root_ids_l41[index]);
    for (i = 0; i < 4; i++) {
        gui_element_set_visible(command_menu_root_ids_l41[index] + command_menu_button_widget_offsets_l41[i], 0);
        gui_element_set_shadow(command_menu_root_ids_l41[index] + command_menu_button_widget_offsets_l41[i], 1);
    }
    gui_page_add_text(0xA0001);
    gui_element_set_position_mp_menu(0xA0001, 0.15f, command_menu_label_heights_l41[index] + 0.055f);
    gui_element_set_scale_level(0xA0001, command_menu_press_label_scales_l41[index], command_menu_press_label_scales_l41[index]);
    gui_element_set_color_level(0xA0001, 0xD0D0D0);
    gui_element_set_shadow(0xA0001, 1);
    gui_element_get_alignment_level(0xA0001, 3, 2);
    gui_element_set_visible(0xA0001, 0);
    gui_group_append_element(0xA0000, 0xA0001);
    for (j = 0; j < 4; j++) {
        command_menu_show_button(arg0, j);
    }
    gui_set_page_root_ntsc(6, 0xA0000);
    gui_context_select(saved);
}
