#ifndef MENU_ENTRY_ARRAY_H
#define MENU_ENTRY_ARRAY_H

#include "common.h"

typedef struct {
    s32 count;
    void **entries;
} MenuEntryArray;

typedef void (*MenuEntryRelease)(void *entry);

s32 func_L00_005081E0(MenuEntryArray *array, s32 entryAddress);

#endif
