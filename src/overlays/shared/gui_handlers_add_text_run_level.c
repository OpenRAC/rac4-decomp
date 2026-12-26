#include "common.h"
#include "names/levels.h"
typedef s32 (*Callback)(f32, f32, void *);
typedef struct {
    u32 key;
    Callback value;
} CallbackEntry;
typedef struct {
    s32 pad;
    s32 count;
    CallbackEntry entries[8];
} CallbackTable;
u8 D_00223396 = 0;
extern Callback gui_handlers_find_text_run_level(CallbackTable *, u32);
/* Adds a key and its callback to a 8-slot open-addressed hash table, unless the table is full or
   already has the key. A slot is free when it is empty or holds the deleted marker; returns 1
   when the entry is added, else 0. */
s32 gui_handlers_add_text_run_level(CallbackTable *table, u32 key, Callback callback)
{
    if (table->count < 8 && !gui_handlers_find_text_run_level(table, key)) {
        s32 i = 0;
        char *values = (char *)table + 12;
        Callback deleted_marker = (Callback)&D_00223396;
        char *keys = (char *)table + 8;
        u32 probe = key & 7;
        for (; i < 8; i++, probe += 0x13D573) {
            u32 offset = (probe & 7) * 8;
            Callback *slot = (Callback *)(values + offset);
            if (!*slot || *slot == deleted_marker) {
                *slot = callback;
                *(u32 *)(keys + offset) = key;
                table->count++;
                return 1;
            }
        }
    }
    return 0;
}
