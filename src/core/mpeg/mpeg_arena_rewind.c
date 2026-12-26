#include "common.h"
#include "names/core.h"

/* Sets the arena's current pointer back to the mark, freeing everything allocated after it. */
void mpeg_arena_rewind(u8 *arena) {
    *(s32 *)(arena + 8) = *(s32 *)(arena + 0xC);
}
