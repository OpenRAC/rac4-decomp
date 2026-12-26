#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32);
extern u8 D_0021F8E8;
extern u8 D_0021F939;
extern u8 challenge_menus_short[];

// Set the first word of the 0xB30-byte entry at `challenge_menus_short` for index to 2 and,
// when D_0021F8E8 is clear, run `ui_play_sound` with 8 (D_0021F939 set) or 6.
void challenge_menu_close(s32 index) {
    *(s32 *)(challenge_menus_short + index * 0xB30) = 2;
    if (D_0021F8E8 == 0) {
        if (D_0021F939 != 0) {
            ui_play_sound(8);
            return;
        }
        ui_play_sound(6);
    }
}
