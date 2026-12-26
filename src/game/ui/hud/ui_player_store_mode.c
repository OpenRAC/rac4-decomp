#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct UiPlayerRecord {
    s32 f0, mode;
    char pad8[0x4C];
} UiPlayerRecord;
extern UiPlayerRecord ui_player_records[];

/* Store the indexed record's mode. */
void ui_player_store_mode(s32 index, s32 mode)
{
    ui_player_records[index].mode = mode;
}
