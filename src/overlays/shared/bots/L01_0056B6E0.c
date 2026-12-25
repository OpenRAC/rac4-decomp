#include "common.h"

extern s32 func_L00_005BC9B8(void *);

typedef struct {
    s32 moby;
    u8 f4;
    u8 pad[0x1F];
} SpawnEntrySlot;

typedef struct {
    u8 pad[0x68];
    SpawnEntrySlot entries[8];
} SpawnWaveEntries;

/* Returns 1 when the wave's spawn timer allows it and the entry does not already have a live
   moby, else 0. */
s32 func_L01_0056B6E0(SpawnWaveEntries *wave, s32 entry_index) {
    if (func_L00_005BC9B8((u8 *)wave + 0x1A2) == 0) {
        return 0;
    }
    if (wave->entries[entry_index].f4 != 0 && wave->entries[entry_index].moby != 0) {
        return 0;
    }
    return 1;
}
