#include "common.h"
#include "names/game.h"

/* Returns the color for a leaderboard marker kind: brighter gray for 0, red-tinted for 2 and
   plain gray otherwise. */
u32 leaderboard_marker_color(s32 kind) {
    u32 color = 0x80808080;
    switch (kind) {
    case 0:
        color = 0x80D0D0D0;
        break;
    case 1:
        break;
    case 2:
        color = 0x807B00C9;
        break;
    }
    return color;
}
