/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Initializes an allocation arena of `b` bytes at `a`, with the current pointer and mark at the
   start. */
void mpeg_arena_init(s32 *arena, s32 start, s32 size) {
    arena[0] = start;
    arena[2] = start;
    arena[1] = size;
    arena[3] = start;
}
