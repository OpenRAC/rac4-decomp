#include "common.h"

typedef struct {
    u32 index;
    u8 flag;
} MenuEntry;

extern u8 D_0021DE30[8];

/* The colour of a menu entry: dark when it is off, another one when it is the selected one. */
u32 func_004D0BD0(const MenuEntry *entry)
{
    if (!entry->flag)
        return !D_0021DE30[entry->index] ? 0x80808080 : 0x8080F0F0;
    return 0x80404040;
}
