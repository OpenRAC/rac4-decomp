#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s16 shrub_class_ids[];

// Find a value in the table and return its index, or 0xFF.
u32 shrub_class_find_index_level(s32 arg0) {
    s32 needle = (s16)arg0;
    u32 result = 0xFF;
    u32 i = 0;
    do {
        result = (shrub_class_ids[i] == needle) ? i : result;
        i = (i + 1) & 0xFF;
    } while (result == 0xFF && i < 0x40);
    return result;
}
