#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct { int value; char rest[12]; } SourceEntry;
typedef struct { char pad[0x18]; SourceEntry entries[9]; unsigned char a; char pad2[11]; unsigned char b; } Source;
typedef struct { int values[8]; } DestEntry;
typedef struct { DestEntry entries[9]; unsigned char a[8]; unsigned char b[8]; int fields[4]; } Dest;
extern Source game_settings[];
extern Dest player_option_slots[];
/* Copies nine setting words and two setting bytes into each of the eight slots of `player_option_slots`,
   then sets its four trailing words to -1. */
void settings_fill_player_slots(void) {
    int i;
    for (i = 0; i < 8; i++) {
        player_option_slots[0].entries[0].values[i] = game_settings[0].entries[0].value;
        player_option_slots[0].entries[1].values[i] = game_settings[0].entries[1].value;
        player_option_slots[0].entries[2].values[i] = game_settings[0].entries[2].value;
        player_option_slots[0].entries[3].values[i] = game_settings[0].entries[3].value;
        player_option_slots[0].entries[4].values[i] = game_settings[0].entries[4].value;
        player_option_slots[0].entries[5].values[i] = game_settings[0].entries[5].value;
        player_option_slots[0].entries[6].values[i] = game_settings[0].entries[6].value;
        player_option_slots[0].entries[7].values[i] = game_settings[0].entries[7].value;
        player_option_slots[0].entries[8].values[i] = game_settings[0].entries[8].value;
        player_option_slots[0].a[i] = game_settings[0].a;
        player_option_slots[0].b[i] = game_settings[0].b;
    }
    player_option_slots[0].fields[0] = -1;
    player_option_slots[0].fields[1] = -1;
    player_option_slots[0].fields[2] = -1;
    player_option_slots[0].fields[3] = -1;
}
