#include "common.h"
#include "names/levels.h"

/* The address 0x5B0 bytes into the block at 0xAC. */
u8 *station_boss_get_spawn_record(u8 *object) {
    return *(u8 **)(object + 0xAC) + 0x5B0;
}
