#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 is_online_game;
typedef struct {
    u8 pad00[0xA8];
    u8 swapped[8];
} Settings;

extern Settings game_settings;

/* Returns the button that stands for `button` with a player's settings: some change places when the player's option is on. */
s32 pad_button_remap_for_player(s32 button, s32 player) {
    if (is_online_game != 1 && button == 1) {
        return 3;
    }
    if (game_settings.swapped[player] != 0) {
        switch (button) {
        case 0x40:
            return 0x44;
        case 4:
        case 8:
            return 1;
        case 0x10:
            return 0x12;
        }
    }
    return button;
}
