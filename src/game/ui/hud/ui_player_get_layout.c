#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 pad00[12]; s32 value; u8 pad10[68]; } Entry;
extern Entry ui_player_records[];

/* Read entries 0..3, return zero for 4, and -1 for every other index. */
s32 ui_player_get_layout(u32 index)
{
    if (index < 4)
        goto found;
    return index == 4 ? 0 : -1;
found:
    return ui_player_records[index].value;
}
