#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 moby_pooled_group_end;
extern s32 moby_pooled_group_first;
extern s32 moby_group_lists[];
extern s32 D_002224B4;

// Clear the table entries between the two bounds and reset the counter.
void moby_groups_reset(void) {
    s32 first = moby_pooled_group_first;
    s32 limit = moby_pooled_group_end;
    if (first < limit) {
        s32 count = limit - first;
        s32 *ptr = moby_group_lists + first;
        do {
            *ptr = 0;
            count--;
            ptr++;
        } while (count != 0);
    }
    D_002224B4 = 0;
}
