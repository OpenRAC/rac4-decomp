#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

u8 gui_handlers_flags_deleted_key = 0;
/* Registers a handler for a type id in a 8-slot hashed table. Returns 1 when added, or 0 when
   the table is full, the type already has a handler or no free slot is found. */
s32 gui_handlers_add_flags(UiCallbackTable *table, u32 type_id, UiStoredCallback handler)
{
    if (table->count < 8 && !gui_handlers_find_flags(table, type_id)) {
        s32 i = 0;
        char *values = (char *)table + 12;
        UiStoredCallback sentinel = (UiStoredCallback)&gui_handlers_flags_deleted_key;
        char *keys = (char *)table + 8;
        u32 probe = type_id & 7;
        for (; i < 8; i++, probe += 0x13D573) {
            u32 offset = (probe & 7) * 8;
            UiStoredCallback *slot = (UiStoredCallback *)(values + offset);
            if (!*slot || *slot == sentinel) {
                *slot = handler;
                *(u32 *)(keys + offset) = type_id;
                table->count++;
                return 1;
            }
        }
    }
    return 0;
}
