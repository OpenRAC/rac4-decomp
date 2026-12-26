#include "menu_entry_array.h"
#include "names/levels.h"

extern s32 sk_insert(MenuEntryArray *array, s32 entryAddress, s32 index);

/* Append an entry and return the resulting count, or zero on failure. */
s32 sk_push(MenuEntryArray *array, s32 entryAddress)
{
    return sk_insert(array, entryAddress, array->count);
}
