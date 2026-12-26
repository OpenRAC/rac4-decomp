#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_message_box_close(s32);
s32 card_check_state = 1;

/* Select the active mode, resetting it when requested. */
void card_check_set_active(s32 active)
{
    if (active) {
        card_check_state = 4;
    } else {
        ui_message_box_close(0);
        card_check_state = 1;
    }
}
