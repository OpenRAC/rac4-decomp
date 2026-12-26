#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuiElementTable {
    s32 f0, count;
    u32 slots[2048];
} GuiElementTable;
u8 gui_table_removed_marker = 0;

/* Remove a key from the open-addressed table and return its stored pointer. */
void *gui_element_table_remove(GuiElementTable *table, u32 key)
{
    char *values = (char *)table + 0xC;
    char *keys = (char *)table + 8;
    s32 attempts = 0;
    u32 probe = key & 0x3FF;
    do {
        s32 offset = (probe & 0x3FF) * 8;
        void **slot = (void **)(values + offset);
        void *current = *slot;
        if (!current)
            return 0;
        if (current != &gui_table_removed_marker) {
            if (*(u32 *)(keys + offset) == key) {
                *slot = &gui_table_removed_marker;
                table->count--;
                return current;
            }
        }
        attempts++;
        probe += 0x13D573;
    } while (attempts < 0x400);
    return 0;
}
