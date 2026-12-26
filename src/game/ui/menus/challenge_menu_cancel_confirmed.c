#include "common.h"
#include "names/game.h"

void ui_play_sound();                                 /* extern */
void challenge_menu_finish();                                  /* extern */
extern s8 D_0021F938;

/* Message box callback: on yes clears D_0021F938, plays sound 14 and calls `challenge_menu_finish`; on no
   plays sound 12. */
void challenge_menu_cancel_confirmed(s32 confirmed) {
    if (confirmed != 0) {
        D_0021F938 = 0;
        ui_play_sound(0xE);
        challenge_menu_finish();
        return;
    }
    ui_play_sound(0xC);
}
