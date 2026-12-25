/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

/* Returns (cursor + offset) wrapped into the range 0 to count - 1. */
s32 voice_wrap_index(s32 offset, s32 cursor, s32 count) {
    return (s32) (count + (cursor + (offset % count))) % count;
}
