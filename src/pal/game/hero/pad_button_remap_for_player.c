#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0xA8];
    u8 remap[0x100];
} Options;

extern s32 is_online_game;
extern Options game_settings;

s32 pad_button_remap_for_player(s32 button, s32 player)
{
    if (is_online_game != 1 && button == 1)
        return 3;
    if (game_settings.remap[player]) {
        switch (button) {
        case 64:
            return 68;
        case 4:
        case 8:
            return 1;
        case 16:
            return 18;
        }
    }
    return button;
}
