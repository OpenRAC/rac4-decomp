#include "common.h"
#include "names/levels.h"

/* Returns the float at +4 of the moby's private data, a charge level that is full at 1. */
f32 charge_node_get_charge_l05(void *moby) {
    return *(f32*)(*(u32*)((u8*)moby + 0xac) + 0x4);
}
