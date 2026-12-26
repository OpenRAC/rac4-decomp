#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_005E6560();
extern s32 moby_array_short;
extern s32 moby_group_last_index_short;
extern s32 moby_group_lists_short[];

typedef struct Type1 {
    u8 pad0[0x6C];
    s32 f6C[1];
    s32 f70[1];
} Type1;

/* Counts the live entries in the two lists of the linked object and returns the count. */
s32 remaining_counter_count_live(u8 *object) {
    Type1 *linked;
    s32 count;
    s32 i;
    s32 j;
    s16 *ent;
    s32 r;

    linked = *(Type1 **)(object + 0xAC);
    count = 0;
    for (i = 0; i < 1; i++) {
        if (linked->f6C[i] != -1) {
            if (func_L00_005E6560(moby_array_short + (linked->f6C[i] << 8)) == 0) {
                count++;
            }
        }
    }

    for (j = 0; j < 1; j++) {
        if (linked->f70[j] != -1) {
            ent = (s16 *)moby_group_lists_short[linked->f70[j]];
            while ((linked->f70[j] & 0xFF) != 0xFF && !(moby_group_last_index_short < linked->f70[j]) && ent != 0) {
                if (ent[-1] < 0 && ent != (s16 *)moby_group_lists_short[linked->f70[j]]) {
                    break;
                }
                r = moby_array_short + ((*(u16 *)ent & 0x7FFF) << 8);
                if (r == 0) {
                    break;
                }
                ent++;
                if (func_L00_005E6560(r) == 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
