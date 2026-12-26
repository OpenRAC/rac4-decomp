#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 pause_menu_states[];
extern u8 level_progress[];
extern s32 current_level;
extern s32 gui_context_current(void);
extern s32 ui_list_get_selection(s32);
extern void ui_menu_push_page(s32, s32);

u8 D_0021F7E8 = 0x01;

/* Menu entry: saves the main page selection and opens screen 14 on levels 1 and 21 once two
   bytes of `level_progress` allow it, otherwise screen 2. */
void pause_menu_open_screen_2_or_14(void)
{
    s32 player;
    s32 selection;
    s32 alternate_unlocked;
    s32 progress;

    player = gui_context_current();
    selection = ui_list_get_selection(player);
    alternate_unlocked = 0;
    D_0021F7E8 = 0;
    *(s32 *)(pause_menu_states + player * 0x1F8) = selection;
    progress = level_progress[0x69];
    if (progress > 0) {
        alternate_unlocked = level_progress[0x1C5] != 0;
    }
    if ((current_level == 1 || current_level == 0x15) && alternate_unlocked != 0) {
        ui_menu_push_page(player, 0xE);
    } else {
        ui_menu_push_page(player, 2);
    }
}
