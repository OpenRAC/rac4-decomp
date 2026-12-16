/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing -fno-strength-reduce */
#include "common.h"

typedef struct {
    s32 count;
    void **entries;
} List;

void *func_L00_0052B2F0(List *list, s32 index)
{
    void *entry;
    s32 last;
    s32 i;

    if (!list->count || index < 0 || index >= list->count)
        return 0;
    entry = list->entries[index];
    last = list->count - 1;
    if (index != last) {
        for (i = index; i < last; i++) {
            list->entries[i] = list->entries[i + 1];
        }
    }
    list->count--;
    return entry;
}
