#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 pad00[0x1C4]; u32 pressed_buttons; u8 pad1C8[0x389]; u8 mode; } PadState;
typedef struct { u8 pad00[0x2F00]; PadState *state; } Object;
extern Object *local_hero_get(s32 index);
extern s32 is_online_game;

/* Returns whether the player asked to pause: button bit 0x800 was pressed, or outside game mode
   1 the controller byte at 0x551 is 1. */
s32 ui_player_wants_pause(s32 player)
{
    PadState *pad = local_hero_get(player)->state;
    s32 result = 0;
    if ((pad->pressed_buttons & 0x800) != 0 || (is_online_game != 1 && pad->mode == 1)) {
        result = 1;
    }
    return result;
}
