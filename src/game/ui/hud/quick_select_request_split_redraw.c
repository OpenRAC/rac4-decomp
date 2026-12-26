#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 quick_select_short[];

// When the two flags are clear and set, ORs 0xC into the word at 0x98 of `quick_select_short` and every 0xB8 bytes after it, twice.
void quick_select_request_split_redraw(void) {
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        s32 i = 1;
        u8 *base = quick_select_short;
        u8 *p = base + 0x98;
        do {
            i -= 1;
            *(s32 *)p = *(s32 *)p | 0xC;
            p += 0xB8;
        } while (i >= 0);
    }
}
