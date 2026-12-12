#include "common.h"

typedef struct {
    u32 index;
    u8 flag;
} MenuEntry;

extern u8 D_0021DEB8__pal[8];

/* Select the menu color from the entry flag and its current selection. */
u32 func_004D1A70(const MenuEntry *entry)
{
    if (!entry->flag)
        return !D_0021DEB8__pal[entry->index] ? 0x80808080 : 0x8080F0F0;
    return 0x80404040;
}
