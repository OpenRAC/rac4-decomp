#include "common.h"
#include "names/game.h"

// Returns the low halfword of the word at offset 0xC.
u16 nav_point_get_node(void *arg0) {
    return *(volatile s32 *)((u8 *)arg0 + 0xC) & 0xFFFF;
}
