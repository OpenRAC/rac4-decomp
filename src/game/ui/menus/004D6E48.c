#include "common.h"
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Type1;
/* Looks for the last entries with the two keys; when both exist, adds the count of the first key
   to the second and hides the first. */
void func_004D6E48(Type1 *entries, s32 from_key, s32 into_key, s32 count)
{
    s32 from = -1;
    s32 into = -1;
    s32 i;
    for (i = 0; i < count; i++) {
        s32 value = entries[i].f0;
        if (value == from_key)
            from = i;
        if (value == into_key)
            into = i;
    }
    if (from >= 0 && into >= 0) {
        entries[into].f4 += entries[from].f4;
        entries[from].f8 = 0;
    }
}
