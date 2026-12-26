#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef s32 (*Callback)(f32, f32, void *);
typedef struct {
    u32 key;
    Callback value;
} Entry;
typedef struct {
    s32 pad;
    s32 count;
    Entry entries[8];
} Table;
u8 gui_handlers_out_float2_deleted_key = 0;
extern Callback gui_handlers_find_out_float2(Table *, u32);
/* Registers a handler for a type id in a 8-slot hashed table. Returns 1 when added, or 0 when
   the table is full, the type already has a handler or no free slot is found. */
s32 gui_handlers_add_out_float2(Table *table, u32 type_id, Callback handler)
{
    if (table->count < 8 && !gui_handlers_find_out_float2(table, type_id)) {
        s32 i = 0;
        char *values = (char *)table + 12;
        Callback sentinel = (Callback)&gui_handlers_out_float2_deleted_key;
        char *keys = (char *)table + 8;
        u32 probe = type_id & 7;
        for (; i < 8; i++, probe += 0x13D573) {
            u32 offset = (probe & 7) * 8;
            Callback *slot = (Callback *)(values + offset);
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
