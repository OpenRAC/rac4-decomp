/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_play_sound(s32);
s32 star_map_travel();

/* Message box callback: accepting starts the selected destination, rejecting plays menu sound
   12. */
void star_map_prompt_callback(void *accepted) {
    if (accepted != NULL) {
        star_map_travel();
        return;
    }
    ui_play_sound(0xC);
}
