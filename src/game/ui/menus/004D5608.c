/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
};

s32 func_0047D3F8(s32, s32);
s32 func_0047D488(s32, s32);

/* Returns whether an extra of type 10 or 11 offered by a shop entry is already unlocked (id 0 of
   type 10 and id 4 of type 11 always are). Returns 0 for other types. */
s32 func_004D5608(Type1 *entry) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v1;
    s32 unlocked;
    s32 var_v0;

    temp_v1 = entry->f0;
    unlocked = 0;
    if (temp_v1 != 0xA) {
        if (temp_v1 == 0xB) {
            temp_a0 = entry->f4;
            unlocked = 1;
            if (temp_a0 != 4) {
                var_v0 = func_0047D488(temp_a0, 1);
                goto block_6;
            }
        }
    } else {
        temp_a0_2 = entry->f4;
        unlocked = 1;
        if (temp_a0_2 != 0) {
            var_v0 = func_0047D3F8(temp_a0_2, 1);
block_6:
            unlocked = var_v0;
        }
    }
    return unlocked;
}
