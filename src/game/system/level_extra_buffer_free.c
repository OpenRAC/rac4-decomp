#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern void libc_free(s32 arg0);
s32 level_extra_buffer = 0;

/* Calls `libc_free` if `level_extra_buffer` is non-zero, then zeros the global. */
void level_extra_buffer_free(void) {
    if (level_extra_buffer != 0) {
        libc_free(level_extra_buffer);
        level_extra_buffer = 0;
    }
}
