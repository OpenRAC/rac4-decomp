#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    void *items[16];
    s32 count;
} PointerList;

/* Returns entry i of a moby list, or 0 when i is out of range. */
void *moby_list_get(const PointerList *list, s32 index)
{
    if (index < 0 || index >= list->count)
        return NULL;

    return list->items[index];
}

extern s32 func_L01_0056D6F8(const u8 *list, const void *item, s32 *index);

/* Remove the item and fill its slot with the previous last entry. */
s32 func_L01_005703B8(PointerList *list, const void *item)
{
    s32 index = -1;

    if (item == NULL)
        return 0;

    if (func_L01_0056D6F8((const u8 *)list, item, &index) != 0) {
        s32 last = --list->count;
        if (index != last)
            list->items[index] = list->items[last];
        return 1;
    }
    return 0;
}

typedef void (*PointerListVisitor)(void *item, void *context);

/* Calls the function with each entry of a moby list and the given argument. Returns 0 when no
   function is given. */
s32 moby_list_for_each(PointerList *list, PointerListVisitor visitor, void *context)
{
    s32 i;
    PointerListVisitor callback;

    if (visitor == NULL)
        return 0;
    callback = visitor;

    for (i = 0; i < list->count; i++)
        callback(list->items[i], context);
    return 1;
}
