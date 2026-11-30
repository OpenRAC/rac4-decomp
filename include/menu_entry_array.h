#ifndef MENU_ENTRY_ARRAY_H
#define MENU_ENTRY_ARRAY_H

#include "common.h"

typedef struct {
    s32 count;
    void **entries;
} MenuEntryArray;

typedef void (*MenuEntryRelease)(void *entry);

#endif
