#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 value;
    u8 pad04[0xC];
} OptionValue;

typedef struct {
    u8 pad00[0x18];
    OptionValue values[9];
    u8 enabled;
    u8 padA9[0xB];
    u8 flag;
} Options;

typedef struct {
    s32 values[9][8];
    u8 enabled[8];
    u8 flags[8];
    s32 indices[4];
} SlotOptions;

extern Options game_settings;
extern SlotOptions player_option_slots;

/* Copies nine setting words and two setting bytes into each of the eight slots of `player_option_slots`,
   then sets its four trailing words to -1. */
void player_options_copy_from_first(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        player_option_slots.values[0][i] = game_settings.values[0].value;
        player_option_slots.values[1][i] = game_settings.values[1].value;
        player_option_slots.values[2][i] = game_settings.values[2].value;
        player_option_slots.values[3][i] = game_settings.values[3].value;
        player_option_slots.values[4][i] = game_settings.values[4].value;
        player_option_slots.values[5][i] = game_settings.values[5].value;
        player_option_slots.values[6][i] = game_settings.values[6].value;
        player_option_slots.values[7][i] = game_settings.values[7].value;
        player_option_slots.values[8][i] = game_settings.values[8].value;
        player_option_slots.enabled[i] = game_settings.enabled;
        player_option_slots.flags[i] = game_settings.flag;
    }
    player_option_slots.indices[0] = -1;
    player_option_slots.indices[1] = -1;
    player_option_slots.indices[2] = -1;
    player_option_slots.indices[3] = -1;
}
