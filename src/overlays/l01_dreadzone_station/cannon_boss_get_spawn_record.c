#include "common.h"
#include "names/levels.h"

/* The address 0x438 bytes into the block at 0xAC. */
u8 *cannon_boss_get_spawn_record(u8 *object) {
    return *(u8 **)(object + 0xAC) + 0x438;
}
