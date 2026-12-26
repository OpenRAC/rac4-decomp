#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u32 index;
    u8 flag;
} MenuEntry;

extern u8 cheat_values[8];

/* The colour of a menu entry: dark when it is off, another one when it is the selected one. */
u32 cheat_menu_row_color(const MenuEntry *entry)
{
    if (!entry->flag)
        return !cheat_values[entry->index] ? 0x80808080 : 0x8080F0F0;
    return 0x80404040;
}
