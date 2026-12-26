#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 ui_play_sound(s32);
extern s32 controls_page_records;

/* Sets the player's controls-page state to 2 (closing) and plays menu sound 12. */
void controls_page_start_closing(s32 player) {
    *(s32 *)((player * 0x10) + (u8 *)&controls_page_records) = 2;
    ui_play_sound(0xC);
}
