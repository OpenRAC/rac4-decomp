#include "common.h"
#include "names/levels.h"

/* Returns the spawner's travel progress, the float at +0x10 of its private data. */
f32 wave_spawner_get_progress_l05(void *spawner) {
    return *(f32*)(*(u32*)((u8*)spawner + 0xac) + 0x10);
}
