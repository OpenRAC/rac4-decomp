#include "menu_entry_array.h"

extern s32 func_L00_0052ACF0(MenuEntryArray *array, s32 entryAddress, s32 index);

/* Append an entry and return the resulting count, or zero on failure. */
s32 func_L00_005081E0(MenuEntryArray *array, s32 entryAddress)
{
    return func_L00_0052ACF0(array, entryAddress, array->count);
}
