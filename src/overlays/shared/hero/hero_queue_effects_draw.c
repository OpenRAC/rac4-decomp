#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, s32);
extern s32 late_draw_callbacks;
extern void hero_draw_effects(void);

// Register the callback once per player, guarded by the +0x25C8 flag.
void hero_queue_effects_draw(u8 *player) {
    if (player[0x25C8] == 0) {
        player[0x25C8] = 1;
        func_L00_005B0038(&late_draw_callbacks, hero_draw_effects, *(s32 *)(player + 0x2EF0));
    }
}
