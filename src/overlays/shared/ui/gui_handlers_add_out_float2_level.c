#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef s32 (*Callback)(f32, f32, void *);
typedef struct {
    u32 type_id;
    Callback handler;
} GuiHandlerEntry;
typedef struct {
    s32 pad;
    s32 count;
    GuiHandlerEntry entries[8];
} GuiHandlerTable;
u8 gui_handlers_out_float2_removed_marker = 0;
extern Callback gui_handlers_find_out_float2_level(GuiHandlerTable *, u32);
/* Registers a handler for a type id in an 8-slot hashed table, reusing empty or removed slots.
   Returns 1 when added, or 0 when the table is full or already has the id. */
s32 gui_handlers_add_out_float2_level(GuiHandlerTable *table, u32 type_id, Callback handler)
{
    if (table->count < 8 && !gui_handlers_find_out_float2_level(table, type_id)) {
        s32 i = 0;
        char *values = (char *)table + 12;
        Callback sentinel = (Callback)&gui_handlers_out_float2_removed_marker;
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
