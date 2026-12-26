#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 current_level;
extern u8 D_000C2900[];
enum { limit = 0xC2500 };
extern s32 libc_malloc(s32);
s32 level_extra_buffer = 0;

/* On levels 1 to 39, allocates a block of 0xC2500 bytes and keeps its pointer, provided the
   address D_000C2900 is at least that large. */
void level_extra_buffer_alloc(void) {
    s32 skip = 0;
    s32 test;
    if (current_level == 0 || current_level >= 40) {
        skip = 1;
    }
    if (skip != 0) {
        test = 1;
    } else {
        test = 0;
    }
    if (test == 0 && limit - 1 < (s32)D_000C2900) {
        level_extra_buffer = libc_malloc(limit);
    }
}


extern void libc_free(s32 arg0);

/* Frees the block kept in `level_extra_buffer`, if any, and clears it. */
void level_extra_buffer_free(void) {
    if (level_extra_buffer != 0) {
        libc_free(level_extra_buffer);
        level_extra_buffer = 0;
    }
}

