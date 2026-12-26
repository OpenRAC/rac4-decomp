#include "common.h"
#include "names/levels.h"
/* Sets the flag byte at +0xE of the moby's private data. */
void charge_node_set_flag_l05(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xAC) + 14) = 1;
}
