#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    s32 a, b;
    void *data;
    char tail[12];
} Item;
typedef struct {
    s32 mode, flags;
    char gap[4];
    Item items[9];
    char list[0x7C];
    f32 timer;
    char tail[4];
} State;
extern State model_viewer_menus[];
extern s32 model_viewer_menu_gui;
extern s32 gui_context_current_pal(void), ui_id_offset_pal(s32 *, s32);
extern void model_viewer_menu_init_gui(void), ui_list_init_with_callback(void *, Item *, s32, void (*)(void *, Item *, s32), s32, s32), ui_list_clear_rows(void *), ui_box_hide_pal(s32, s32), ui_window_set_rect_from_element_pal(s32, s32, s32), ui_windows_set_count(s32, s32);
/* Builds the current player's model viewer screen: widgets, 9-row list, spin step and window. */
void model_viewer_menu_init(void)
{
    s32 index = gui_context_current_pal();
    State *p = model_viewer_menus + index;
    model_viewer_menu_init_gui();
    p->mode = 0;
    ui_list_init_with_callback(p->list, p->items, 9, 0, 0, 0);
    p->timer = 0.024543693f;
    ui_box_hide_pal(index, 0);
    ui_window_set_rect_from_element_pal(index, 0, ui_id_offset_pal(&model_viewer_menu_gui, 0x12));
    ui_windows_set_count(index, 1);
    ui_list_clear_rows(p->list);
    p->flags = 7;
}
