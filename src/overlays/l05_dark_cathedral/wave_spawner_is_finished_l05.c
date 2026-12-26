#include "common.h"
#include "names/levels.h"

/* Returns 1 when the spawner's flag at +0x2D is set, which the spawn update does once its wave
   is finished. */
s32 wave_spawner_is_finished_l05(void *spawner) {
    return *(u8*)(*(u32*)((u8*)spawner + 0xAC) + 45) != 0;
}
