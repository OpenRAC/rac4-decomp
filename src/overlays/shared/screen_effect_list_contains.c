#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xB8];
    s32 list[4];
} Table;

extern Table screen_effect_state;

/* Says whether the value, which 0 never is, stands in the table's list of four. */
s32 screen_effect_list_contains(s32 value) {
    s32 i;

    if (value == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (screen_effect_state.list[i] == value) {
            return 1;
        }
    }
    return 0;
}
