#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_005B0038(void *, void *, s32);
extern s32 D_002221D4;
extern void hero_overlay_draw(void);

// Register the callback once per player, guarded by the +0x25C9 flag.
void hero_queue_overlay_draw(u8 *player) {
    if (player[0x25C9] == 0) {
        player[0x25C9] = 1;
        func_005B0038(&D_002221D4, hero_overlay_draw, *(s32 *)(player + 0x2EF0));
    }
}
