#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 moby_pvar_list_add_unique(s32, s32, s32, s32);
extern s32 moby_array_start_short;
extern s32 moby_array_end;

// Walks 0x100-byte records from `moby_array_start_short` until one equals arg1 or the end value, then calls `moby_pvar_list_add_unique` for the matching index.
s32 moby_group_add_moby(s32 arg0, s32 arg1) {
    s32 ptr = moby_array_start_short;
    s32 result = 0;
    s32 count = 0;

    while (ptr != moby_array_end) {
        if (ptr == arg1) {
            result = moby_pvar_list_add_unique(arg0, count, moby_array_end, arg1);
            break;
        }
        count++;
        ptr += 0x100;
    }
    return result;
}
