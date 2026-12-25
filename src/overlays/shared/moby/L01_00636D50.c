#include "common.h"

extern s32 D_00354720_[];
#define D_00354720 (D_00354720_[0])

/* Returns the address of entry index of the 64-entry table at D_00354720 (0x50 bytes each), or
   null when out of range. */
void *func_L01_00636D50(u32 index) {
    void *entry;

    entry = NULL;
    if (index < 0x40U) {
        entry = (void *)((char *)&D_00354720 + index * 0x50);
    }
    return entry;
}
