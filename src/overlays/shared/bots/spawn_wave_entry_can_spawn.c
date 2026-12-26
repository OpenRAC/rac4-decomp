#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005BC9B8(void *);

typedef struct {
    s32 moby;
    u8 has_moby;
    u8 pad[0x1F];
} SpawnEntrySlot;

typedef struct {
    u8 pad[0x68];
    SpawnEntrySlot entries[8];
} SpawnWaveEntries;

/* Returns 1 when the wave's spawn timer allows it and the entry does not already have a live
   moby, else 0. */
s32 spawn_wave_entry_can_spawn(SpawnWaveEntries *wave, s32 entry_index) {
    if (func_L00_005BC9B8((u8 *)wave + 0x1A2) == 0) {
        return 0;
    }
    if (wave->entries[entry_index].has_moby != 0 && wave->entries[entry_index].moby != 0) {
        return 0;
    }
    return 1;
}
