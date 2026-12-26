#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0x154];
    s32 f158;
    u8 pad15C[0x14];
} Entry;

extern s32 map_state_short[];
extern Entry map_views_short[];
void map_shared_screen_close(void);

// PAL version of func_004AD3E0: clear bit index of the mask `map_state_short`[0] (running
// `map_shared_screen_close` once no bit is left), then set +0x158 of the 0x170-byte entry for
// that index to -1 (PAL only) and its first word to 1.
void map_screen_close(s32 index) {
    s32 value = map_state_short[0] & ~(1 << index);
    map_state_short[0] = value;
    if (value == 0) map_shared_screen_close();
    map_views_short[index].f158 = -1;
    map_views_short[index].f0 = 1;
}
