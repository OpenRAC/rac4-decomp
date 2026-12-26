#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char gui_table_removed_marker;

/* Looks up key in the 1024-entry open-addressed element table and returns its value, or null;
   removed entries are skipped. */
void *gui_element_table_find(void *table, u32 key)
{
    u8 *keys = (u8 *)table + 8;
    s32 i;
    u32 slot;
    void *removed_marker;

    table = (u8 *)table + 12;
    i = 0;
    removed_marker = &gui_table_removed_marker;
    slot = key & 0x3FF;
    for (; i < 1024; i++) {
        u32 offset = (slot & 0x3FF) << 3;
        void *value = *(void **)((u8 *)table + offset);

        if (value == NULL) {
            return NULL;
        }
        if (*(u32 *)(keys + offset) == key && value != removed_marker) {
            return value;
        }
        slot += 0x13D573;
    }
    return NULL;
}
