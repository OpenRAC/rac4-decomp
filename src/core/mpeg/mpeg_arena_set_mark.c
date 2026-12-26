#include "common.h"
#include "names/core.h"

/* Remembers the arena's current pointer as the mark. */
void mpeg_arena_set_mark(u8 *arena) {
    *(s32 *)(arena + 0xC) = *(s32 *)(arena + 8);
}
