/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 key;
    s32 val;
} GuiElementSlot;

typedef struct {
    s32 f0;
    s32 count;
    GuiElementSlot entries[1024];
} GuiElementTable;

s32 gui_element_table_find();
extern s32 gui_table_removed_marker_short[];

/* Inserts key/val into an open-addressed hash table (empty or tombstone slots); returns 1 on insert. */
s32 gui_element_table_insert(GuiElementTable *tbl, s32 key, s32 val)
{
    s32 i;
    s32 idx;
    s32 v;

    if (tbl->count >= 0x400) {
        return 0;
    }
    if (gui_element_table_find() != 0) {
        return 0;
    }
    for (i = 0; i < 0x400; i++) {
        idx = ((key & 0x3FF) + i * 0x13D573) & 0x3FF;
        v = tbl->entries[idx].val;
        if (v == 0 || v == (s32)gui_table_removed_marker_short) {
            tbl->entries[idx].val = val;
            tbl->entries[idx].key = key;
            tbl->count++;
            return 1;
        }
    }
    return 0;
}
