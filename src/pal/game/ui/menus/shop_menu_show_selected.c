#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char pad[8];
    s32 *data;
    char pad2[0xC];
} UiListRow;

typedef struct {
    char pad[0x34];
    UiListRow *rows;
    char pad2[0x18];
    s32 item_count;
    s32 selected_index;
} UiList;

typedef struct {
    s32 mode;
    s32 flags;
    char pad8[0x1304];
    char context[0x6C];
    char pad1378[0x3A];
} State;

extern State shop_menu;
extern UiList shop_menu_list;
extern s32 shop_menu_widgets;
extern const char shop_menu_blank_text[];
extern s32 ui_id_offset(s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_visible(s32, s32);
extern void ui_list_get_selected_rect(void *, f32 *, f32 *, f32 *, f32 *);
extern void ui_box_set_rect(s32, s32, s32, f32, f32, f32, f32);
extern void *hud_moby_get(s32);
extern void shop_menu_show_bot_part(void *, void *, u32);
extern void menu_preview_load_texture_set(s32, s32);
extern u32 bot_skin_get_selected(u32);
extern u32 bot_model_part_get_selected(u32);
extern void gui_moby_animate_and_draw(void *);
extern void moby_update_pose(void *);
extern void moby_update_bounds(void *);

/* Entry selected by `shop_menu_list`.f54, or 0 when the index is negative. */
static inline UiListRow *func_004D61E8_current(void)
{
    UiList *cfg = &shop_menu_list;

    if (cfg->selected_index < 0)
        return 0;
    return &cfg->rows[cfg->selected_index];
}

/* Shows the selected entry's texts and sets both objects by entry kind (else default texts), then clears flag bit 1. */
void shop_menu_show_selected(void)
{
    s32 *entry;
    void *first;
    void *second;
    f32 x, y, w, h;

    if (shop_menu_list.item_count != 0) {
        entry = func_004D61E8_current()->data;
        gui_element_set_text(ui_id_offset(&shop_menu_widgets, 0x17), text_get(entry[3]));
        gui_element_set_text(ui_id_offset(&shop_menu_widgets, 0x12), text_get(entry[5]));
        ui_list_get_selected_rect(&shop_menu_list, &x, &y, &w, &h);
        ui_box_set_rect(0, 0, 0, x, y, w, h);
        first = hud_moby_get(0);
        second = hud_moby_get(1);
        if (first != 0 && second != 0) {
            entry = func_004D61E8_current()->data;
            switch (entry[0]) {
            case 11:
                shop_menu_show_bot_part(first, second, entry[1]);
                menu_preview_load_texture_set((s32)first, bot_skin_get_selected(0));
                break;
            case 10:
                shop_menu_show_bot_part(first, second, bot_model_part_get_selected(0));
                menu_preview_load_texture_set((s32)first, entry[1]);
                break;
            default:
                shop_menu_show_bot_part(first, second, bot_model_part_get_selected(0));
                menu_preview_load_texture_set((s32)first, bot_skin_get_selected(0));
                break;
            }
            gui_moby_animate_and_draw(first);
            moby_update_pose(first);
            moby_update_bounds(first);
            gui_moby_animate_and_draw(second);
            moby_update_pose(second);
            moby_update_bounds(second);
        }
    } else {
        gui_element_set_text(ui_id_offset(&shop_menu_widgets, 0x12), text_get(0x2F29));
        gui_element_set_text(ui_id_offset(&shop_menu_widgets, 0x17), shop_menu_blank_text);
        gui_element_set_visible(ui_id_offset(&shop_menu_widgets, 0x17), 0);
    }
    shop_menu.flags &= ~2;
}
