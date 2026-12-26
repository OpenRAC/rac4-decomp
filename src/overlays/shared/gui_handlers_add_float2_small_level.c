#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef s32 (*Callback)(void *, u32);
typedef struct {
    u32 key;
    Callback value;
} CallbackEntry;
typedef struct {
    s32 pad;
    s32 count;
    CallbackEntry entries[3];
} CallbackTable;
u8 gui_handlers_float2_small_removed_marker = 0;
extern Callback gui_handlers_find_float2_small_level(CallbackTable *, u32);
/* Adds a key and its callback to a 3-slot open-addressed hash table, unless the table is full or
   already has the key. A slot is free when it is empty or holds the deleted marker; returns 1
   when the entry is added, else 0. */
s32 gui_handlers_add_float2_small_level(CallbackTable *table, u32 key, Callback value)
{
    if (table->count < 3 && !gui_handlers_find_float2_small_level(table, key)) {
        s32 attempts = 0;
        u32 size = 3;
        char *values = (char *)table + 12;
        Callback deleted_marker = (Callback)&gui_handlers_float2_small_removed_marker;
        char *keys = (char *)table + 8;
        u32 step = 0;
        for (; attempts < 3; attempts++, step += 0x13D573) {
            u32 offset = ((step + key % size) % size) * 8;
            Callback *slot = (Callback *)(values + offset);
            if (!*slot || *slot == deleted_marker) {
                *slot = value;
                *(u32 *)(keys + offset) = key;
                table->count++;
                return 1;
            }
        }
    }
    return 0;
}
