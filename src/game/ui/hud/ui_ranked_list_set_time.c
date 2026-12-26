#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_ranked_list_short[];

// Record the new value in field 0xC0, marking the record dirty if it changed.
void ui_ranked_list_set_time(s32 arg0) {
    u8 *base = (u8 *)ui_ranked_list_short;

    if (*(s32 *)(base + 0xC0) != arg0) {
        *(s32 *)(base + 0xC0) = arg0;
        *(u8 *)ui_ranked_list_short = 1;
    }
}
