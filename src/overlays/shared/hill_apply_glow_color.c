#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 hill_glow_color[];

// Sets two words of the sub-object at +0xAC to a global OR 0x1F000000.
void hill_apply_glow_color(u8 *arg0) {
    u8 *sub = *(u8 **)(arg0 + 0xAC);
    s32 v = hill_glow_color[0] | 0x1F000000;
    *(s32 *)(sub + 0x6C) = v;
    *(s32 *)(sub + 0x68) = v;
}
