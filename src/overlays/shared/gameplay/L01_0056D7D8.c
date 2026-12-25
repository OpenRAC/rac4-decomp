#include "common.h"
#include "names/levels.h"

typedef struct {
    void *f0[16];
    s32 f40;
} Type1;

extern s32 moby_list_find(const u8 *list, const void *item, s32 *out_index);

/* Removes item from the list at list, moving the last entry into its slot; returns 1 when found. */
s32 func_L01_0056D7D8(Type1 *list, void *item) {
    s32 idx;
    s32 count;

    idx = -1;
    if (item == NULL) {
        return 0;
    }
    if (moby_list_find((const u8 *)list, item, &idx) != 0) {
        count = list->f40 - 1;
        list->f40 = count;
        if (idx != count) {
            list->f0[idx] = list->f0[count];
        }
        return 1;
    }
    return 0;
}
