#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { char _p[0xC]; u8 fC; char _pd[3]; s32 flags; char _p14[0xB1C]; } ChallengeMenu;
extern ChallengeMenu challenge_menus[];
extern s32 challenge_menu_widgets;
s32 gui_context_current(void);
void ui_box_detach(s32, s32, s32, s32);
void challenge_menu_release_images(void);
void ui_player_set_mode(s32, s32);
void ui_menu_enter_pending_page(s32);
/* Clears the current menu record's flags, detaches its binding and closes the screen, by
   `ui_player_set_mode` when byte 0xC is set and `ui_menu_enter_pending_page` otherwise. */
void challenge_menu_shutdown(void) {
    s32 context = gui_context_current();
    ChallengeMenu *menu;
    challenge_menus[context].flags = 0;
    menu = &challenge_menus[context];
    ui_box_detach(context, 0, challenge_menu_widgets, 0);
    challenge_menu_release_images();
    if (menu->fC != 0) {
        ui_player_set_mode(context, 0);
    } else {
        ui_menu_enter_pending_page(context);
    }
}
