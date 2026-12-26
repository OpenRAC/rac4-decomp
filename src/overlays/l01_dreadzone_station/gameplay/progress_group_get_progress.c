/* cflags: -ffast-math @divpad */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 moby_array;
extern s32 progress_group_sum_class_values(s32 owner, s32 *list);
/* Returns the group's progress from 0 to 1: the values of the members' lists in up to four
   groups of class 0x2037, divided by the total at pvars +0x60. */
f32 progress_group_get_progress(u8 *moby) {
    s32 *vars;
    s32 *p;
    s32 i;
    s32 total;
    u8 *member;
    f32 progress;
    vars = *(s32 **)(moby + 0xAC);
    total = 0;
    p = vars;
    for (i = 3; i >= 0;) {
        if (*p != -1) {
            member = (u8 *)moby_array + (*p << 8);
            if (!member) {
                i--;
                p++;
                continue;
            }
            if (*(s16 *)(member + 0xBC) == 0x2037 && *(s32 *)(member + 0xAC) != 0) {
                total += progress_group_sum_class_values((s32)moby, *(s32 **)(member + 0xAC));
            }
        }
        i--;
        p++;
    }
    progress = (f32)total / *(f32 *)((u8 *)vars + 0x60);
    progress = progress < 1.0f ? progress : 1.0f;
    progress = progress > 0.0f ? progress : 0.0f;
    return progress;
}
