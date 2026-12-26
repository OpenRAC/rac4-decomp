#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct TableEntry {
    s32 key;
    s32 value;
    u8 *record;
} TableEntry;

extern TableEntry class_vtable_entries[];
extern u8 class_vtable_records[];
extern s32 extra_class_count;
extern s32 empty_class_count;
extern s32 D_00242FC0[];
extern s32 D_00245F50[];
extern u8 extra_class_vtable_indices[];
extern u8 empty_class_vtable_indices[];

/* Finds the table entry with this key (or the -1 terminator) and stores its value and record index in one of two lists. */
void moby_class_bind_vtable(s32 key, s32 second)
{
    s32 i;

    for (i = 0; class_vtable_entries[i].key != -1 && class_vtable_entries[i].key != key; i++) {
    }
    if (second) {
        D_00245F50[empty_class_count] = class_vtable_entries[i].value;
        empty_class_vtable_indices[empty_class_count] = (class_vtable_entries[i].record - class_vtable_records) >> 5;
    } else {
        D_00242FC0[extra_class_count] = class_vtable_entries[i].value;
        extra_class_vtable_indices[extra_class_count] = (class_vtable_entries[i].record - class_vtable_records) >> 5;
    }
}
