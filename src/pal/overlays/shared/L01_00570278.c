#include "common.h"

typedef struct {
    void *items[16];
    s32 count;
} PointerList;

/* Read the pointer at a valid list index. */
void *func_L01_00570278(const PointerList *list, s32 index)
{
    if (index < 0 || index >= list->count)
        return NULL;

    return list->items[index];
}
