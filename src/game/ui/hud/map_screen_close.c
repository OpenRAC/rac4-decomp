#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 map_state_short[];
extern u8 map_views_short[];
void map_shared_screen_close(void);

// Clear bit index of the mask `map_state_short`[0] (running `map_shared_screen_close` once no bit is
// left) and set the first word of the 0x170-byte entry at `map_views_short` for that
// index to 1.
void map_screen_close(s32 index) {
    s32 value = map_state_short[0] & ~(1 << index);
    map_state_short[0] = value;
    if (value == 0) map_shared_screen_close();
    *(s32 *)(map_views_short + index * 0x170) = 1;
}
