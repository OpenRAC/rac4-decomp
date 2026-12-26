#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_list_select_previous(void *), ui_list_select_next(void *), ui_play_sound(s32);
typedef struct UiList {
    char pad[0x50];
    s32 item_count, selected_index;
} UiList;
extern UiList skin_menu_list[];
typedef struct SkinMenu {
    s32 f0;
    u32 flags;
} SkinMenu;
extern SkinMenu skin_menu[];
/* Moves the skin list selection when it has at least two rows, playing the move sound or the
   refusal sound when it did not move, and marks dirty bit 2. */
void skin_menu_move(s32 direction)
{
    if (skin_menu_list[0].item_count >= 2) {
        s32 old_selected = skin_menu_list[0].selected_index;
        if (direction)
            ui_list_select_previous(skin_menu_list);
        else
            ui_list_select_next(skin_menu_list);
        if (old_selected == skin_menu_list[0].selected_index)
            ui_play_sound(4);
        else
            ui_play_sound(0);
        skin_menu[0].flags |= 2;
        return;
    }
    ui_play_sound(4);
}
