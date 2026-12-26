#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct S4AB120 {
    s32 unk0;
    u8 pad4[0x154];
    s32 unk158;
    u8 pad15C[0x14];
} S4AB120;

extern S4AB120 map_views[];

/* Returns whether a player's map has a selection kind set and is not in state 7 or 8. */
s64 map_selection_is_active(s32 player) {
    s64 ret = 0;
    s32 t;

    if (map_views[player].unk158 != -1) {
        s32 state = map_views[player].unk0;
        if (state != 7) {
            ret = (t = state != 8);
        }
    }
    return ret;
}
