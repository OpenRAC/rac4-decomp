/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 line_sound_create(s32, s32);

/* Creates a line sound with both arguments 0. */
u32 line_sound_create_empty(void) {
    return line_sound_create(0, 0);
}
