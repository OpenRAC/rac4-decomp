#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 ui_lists[];
extern s32 gui_context_current_pal(void);
extern s32 ui_list_get_selection(s32);
extern s32 ui_list_item_is_enabled(s32);
extern void ui_list_move_selection(s32);
extern void ui_list_handle_input(s32);
extern f32 ui_value_approach(void *, s32);
extern void ui_list_layout(s32);
extern void asset_cache_release_handle(s32);
extern void gui_element_set_image_index(s32, s32);

/* Updates the current context's list: runs `ui_list_handle_input` once it is fully open and unchanged,
   otherwise eases its fade values, and releases its image after it fades out. */
void ui_list_popup_update(void) {
    s32 context = gui_context_current_pal();
    s32 *list = ui_lists + context * 0x80;
    f32 value;
    f32 zero;
    s32 first;
    s32 second;

    if (((u8 *)list)[0x24] != 0) {
        if (*(f32 *)(list + 0xA) == 1.0f && list[0xC] == list[0xD]) {
            if (ui_list_item_is_enabled(ui_list_get_selection(context)) == 0) {
                ui_list_move_selection(1);
            }
            ui_list_handle_input(context);
            return;
        }
    }
    value = *(f32 *)(list + 0xA);

fallback:
    zero = 0.0f;
    if (value != zero || ((u8 *)list)[0x24] != 0) {
        first = ui_value_approach(list + 0xA, ((u8 *)list)[0x24]) != zero;
        second = ui_value_approach(list + 0xE, 0) != zero;
        if ((second | first) != 0) {
            ui_list_layout(context);
        }
        return;
    }

    if (list[0x14] == 0) {
        return;
    }
    asset_cache_release_handle(list[0x14]);
    list[0x14] = 0;
    gui_element_set_image_index(context * 0x40 + 0x140004, 0);
}
