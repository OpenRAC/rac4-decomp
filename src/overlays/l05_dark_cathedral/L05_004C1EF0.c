#include "common.h"

/* Returns the spawner's travel progress, the float at +0x10 of its private data. */
f32 func_L05_004C1EF0(void *spawner) {
    return *(f32*)(*(u32*)((u8*)spawner + 0xac) + 0x10);
}
