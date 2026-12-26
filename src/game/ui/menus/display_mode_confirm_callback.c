#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern void ui_play_sound(int);
extern void display_mode_set(int);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, const char *);
extern int av_options_page;
extern int av_options_progressive_scan_element[];
unsigned char display_mode_change_pending = 0;
extern unsigned char display_confirm_countdown_active;
extern int progressive_scan;
extern char av_options_choice_texts[];
/* Select the panel mode and refresh its displayed text. */
void display_mode_confirm_callback(int accepted)
{
    s32 element;
    if (!accepted) {
        ui_play_sound(4);
        display_mode_set(0);
    } else
        ui_play_sound(11);
    display_mode_change_pending = 0;
    display_confirm_countdown_active = 0;
    element = ui_id_offset(&av_options_page, av_options_progressive_scan_element[0]);
    gui_element_set_text(element, av_options_choice_texts + progressive_scan * 48);
}

extern void func_004985F0(int);
extern void func_004BBB50(int);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_005062D0(s32, const char *);
extern int D_002218E0;
extern int D_003D9624[];
extern unsigned char weapon_mod_menu_sizes_pending;
extern int blur_ping_buffer;
extern char av_options_choice_texts[];

extern s32 ui_take_menu_button(s32 mode);
extern s32 gui_context_current(void);
extern void ui_menu_back(s32 context);
extern void av_options_change_value(s32 direction);
extern void av_options_move_tab(s32 direction);
extern void av_options_close_all(void);

/* Unless a display-mode change is pending, reads menu input 6 and acts on it: back, tab changes
   or closing the menus. */
void av_options_handle_input(void)
{
    if (!display_mode_change_pending) {
        s32 direction = 0;
        switch (ui_take_menu_button(6)) {
        case 2:
            ui_menu_back(gui_context_current());
            break;
        case 7:
            direction = 1;
        case 1:
        case 8:
            av_options_change_value(direction);
            break;
        case 5:
            direction = 1;
        case 6:
            av_options_move_tab(direction);
            break;
        case 13:
            av_options_close_all();
            break;
        }
    }
}
