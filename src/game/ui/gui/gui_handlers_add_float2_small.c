#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef s32 (*Callback)(void *, u32);
typedef struct {
    u32 key;
    Callback value;
} Entry;
typedef struct {
    s32 pad;
    s32 count;
    Entry entries[3];
} Table;
u8 gui_handlers_float2_small_deleted_key = 0;
extern Callback gui_handlers_find_float2_small(Table *, u32);
/* Registers a handler for a type id in a 3-slot hashed table. Returns 1 when added, or 0 when
   the table is full, the type already has a handler or no free slot is found. */
s32 gui_handlers_add_float2_small(Table *table, u32 type_id, Callback handler)
{
    if (table->count < 3 && !gui_handlers_find_float2_small(table, type_id)) {
        s32 attempts = 0;
        u32 size = 3;
        char *values = (char *)table + 12;
        Callback deleted = (Callback)&gui_handlers_float2_small_deleted_key;
        char *keys = (char *)table + 8;
        u32 step = 0;
        for (; attempts < 3; attempts++, step += 0x13D573) {
            u32 offset = ((step + type_id % size) % size) * 8;
            Callback *slot = (Callback *)(values + offset);
            if (!*slot || *slot == deleted) {
                *slot = handler;
                *(u32 *)(keys + offset) = type_id;
                table->count++;
                return 1;
            }
        }
    }
    return 0;
}
