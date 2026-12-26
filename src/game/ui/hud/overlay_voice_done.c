/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 game_state_request_previous(s32, s32);
s32 ui_message_box_close(s32);
extern s32 game_state_view[];
#define D_0021DDB4 (D_0021DDB4_[0])

/* Stops channel 4 and, when the menu mode is 4, closes the overlay. */
void overlay_voice_done(void) {
    ui_message_box_close(4);
    if (game_state == 4) {
        game_state_request_previous(0, 0);
    }
}
