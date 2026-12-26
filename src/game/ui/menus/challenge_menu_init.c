#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
void ui_boxes_set_count(s32, s32);
void ui_box_attach_before(s32, s32, s32, s32, s32);
void ui_window_set_rect_from_element(s32, s32, s32);
void ui_windows_set_count(s32, s32);
void ui_anim_set_visible(void *, s32);
void ui_anim_set_rect_from_element(void *, s32, s32);
void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
void ui_list_set_validator(void *, void *);
s32 ui_id_offset(s32 *, s32);
void challenge_menu_init_groups();
void challenge_menu_build_widgets();
s32 gui_context_current();
void gui_group_append_element(s32, s32);
extern s32 challenge_menu_widgets_short;
typedef struct { s32 f0; s32 f4; s32 f8; u8 fC; s32 f10; } ChallengeMenu;
extern u8 challenge_menus_short[];
extern void challenge_menu_row_selectable(void);
extern void challenge_menu_draw_row(void);
/* Builds the challenge list screen for the current context: creates the widgets, sets up the
   scrolling list with its row and selectable callbacks, and resets the menu record. */
void challenge_menu_init(void) {
    s32 temp_s1_2;
    s32 context;
    s32 record_offset;
    u8 *menu;
    u8 *list;

    context = gui_context_current();
    record_offset = context * 0xB30;
    menu = record_offset + challenge_menus_short;
    challenge_menu_init_groups();
    challenge_menu_build_widgets();
    list = menu + 0xAB4;
    ui_list_init_with_callback(list, menu + 0x64, 0x42, challenge_menu_draw_row, 0x30, 1);
    gui_group_append_element(challenge_menu_widgets_short, *(s32 *)(list + 0x2C));
    ui_list_set_validator(list, &challenge_menu_row_selectable);
    ui_anim_set_rect_from_element(list, ui_id_offset(&challenge_menu_widgets_short, 0xE), 1);
    ui_anim_set_visible(list, 1);
    ui_window_set_rect_from_element(context, 0, ui_id_offset(&challenge_menu_widgets_short, 0xF));
    ui_windows_set_count(context, 1);
    temp_s1_2 = challenge_menu_widgets_short;
    ui_box_attach_before(context, 0, temp_s1_2, ui_id_offset(&challenge_menu_widgets_short, 0xF), 0);
    ui_boxes_set_count(context, 1);
    *(s32 *)(challenge_menus_short + record_offset + 0x10) = 7;
    ((ChallengeMenu *)menu)->f8 = 0;
    ((ChallengeMenu *)menu)->fC = 0;
    ((ChallengeMenu *)menu)->f0 = 0;
}
