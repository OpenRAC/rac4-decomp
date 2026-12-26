#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xB8];
    s32 list[4];
} Table;

extern Table menu_preview;

/* Says whether the value, which 0 never is, stands in the table's list of four. */
s32 menu_preview_owns_moby(s32 value) {
    s32 i;

    if (value == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (menu_preview.list[i] == value) {
            return 1;
        }
    }
    return 0;
}
