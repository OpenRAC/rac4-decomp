#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern s32 is_multiplayer;

// Clear the first count words at +0x230 of a1 (6 in mode 1 of `is_multiplayer`,
// otherwise 12).
void hover_ship_gun_clear_targets(u8 *unused0, u8 *record) {
    s32 i;
    s32 count = (is_multiplayer == 1) ? 6 : 12;
    s32 *p = (s32 *)(record + 0x230);
    for (i = 0; i < count; i++) {
        if (p[i] != 0) p[i] = 0;
    }
}
