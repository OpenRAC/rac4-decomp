#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 index;
    u8 flag;
} MenuEntry;

extern u8 cheat_values[8];

/* Select the menu color from the entry flag and its current selection. */
u32 cheat_menu_row_color(const MenuEntry *entry)
{
    if (!entry->flag)
        return !cheat_values[entry->index] ? 0x80808080 : 0x8080F0F0;
    return 0x80404040;
}
