#include "common.h"
#include "names/levels.h"

/* Clears the flag byte at +0xE of the moby's private data. */
void charge_node_clear_flag_l05(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0xE) = 0;
}
