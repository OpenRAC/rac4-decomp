#include "common.h"
#include "names/levels.h"

typedef struct {
    void *mobys[16];
    s32 count;
} MobyList;

extern s32 moby_list_find(const u8 *list, const void *item, s32 *out_index);

/* Removes item from the list at list, moving the last entry into its slot; returns 1 when found. */
s32 moby_list_remove(MobyList *list, void *item) {
    s32 idx;
    s32 count;

    idx = -1;
    if (item == NULL) {
        return 0;
    }
    if (moby_list_find((const u8 *)list, item, &idx) != 0) {
        count = list->count - 1;
        list->count = count;
        if (idx != count) {
            list->mobys[idx] = list->mobys[count];
        }
        return 1;
    }
    return 0;
}
