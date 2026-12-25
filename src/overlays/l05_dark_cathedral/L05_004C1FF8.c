#include "common.h"

/* Returns 1 when the spawner's flag at +0x2D is set, which the spawn update does once its wave
   is finished. */
s32 func_L05_004C1FF8(void *spawner) {
    return *(u8*)(*(u32*)((u8*)spawner + 0xAC) + 45) != 0;
}
