#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_player_records_short[];

// OR the given bits into the word at offset 8 of the per-index record.
void ui_player_add_flags(s32 arg0, s32 arg1) {
    u8 *base = ui_player_records_short;

    base += 8;
    *(s32 *)(base + arg0 * 0x54) |= arg1;
}
