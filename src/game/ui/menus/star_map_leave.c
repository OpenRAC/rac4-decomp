#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern char star_map_menus[];
extern s32 star_map_page;
extern s32 message_voice_stop(void);
extern s32 gui_context_current(void);
extern void ui_box_detach(s32, s32, s32, s32);
extern void star_map_release_gui(void);
void ui_player_set_mode(s32 arg0, s32 arg1);
void ui_menu_enter_pending_page(s32 arg0);
/* Closes the star map screen for the current player, then either calls `ui_player_set_mode` or pops the
   menu, depending on byte +8. */
void star_map_leave(void)
{
    char *menu;
    s32 player;
    message_voice_stop();
    player = gui_context_current();
    menu = star_map_menus + player * 600;
    *(s32 *)(menu + 4) = 0;
    ui_box_detach(player, 0, star_map_page, 0);
    star_map_release_gui();
    if (*(u8 *)(menu + 8))
        ui_player_set_mode(player, 0);
    else
        ui_menu_enter_pending_page(player);
}
