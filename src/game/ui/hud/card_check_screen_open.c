/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"



s32 card_check_screen_get();
void gui_id_base_reset(s32);
s32 gui_queue_screen(s32);
extern s32 card_check_state;
extern s32 D_0021F65C;


/* Opens the screen from `card_check_screen_get` and starts its memory card check at state 1. */
s32 card_check_screen_open(void) {
    s32 result;
    gui_id_base_reset(card_check_screen_get());
    result = gui_queue_screen(card_check_screen_get());
    D_0021F65C = 0;
    card_check_state = 1;
    return result;
}
