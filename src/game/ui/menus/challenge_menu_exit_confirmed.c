#include "common.h"
#include "names/game.h"

extern s8 D_0021F93A;
extern s8 D_0021F939;

void ui_play_sound();                                 /* extern */
void pause_menu_request_open_sound();                                  /* extern */
void challenge_menu_finish();                                  /* extern */
extern s8 D_0021F938;

/* Message box callback for leaving: on yes clears the three flag bytes, plays sound 14 and calls
   `challenge_menu_finish`; on no plays sound 12. */
void challenge_menu_exit_confirmed(s32 confirmed) {
    if (confirmed != 0) {
        pause_menu_request_open_sound();
        D_0021F93A = 0;
        D_0021F939 = 0;
        D_0021F938 = 0;
        ui_play_sound(0xE);
        challenge_menu_finish();
        return;
    }
    ui_play_sound(0xC);
}
