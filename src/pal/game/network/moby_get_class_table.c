#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct TableEntry {
    s32 key;
    s32 value;
    u8 *record;
} TableEntry;

typedef struct Moby {
    u8 pad0[0x22];
    u8 class_slot;
    u8 pad23[0x99];
    s16 class_id;
} Moby;

extern TableEntry class_vtable_entries[];
extern u8 class_vtable_records[];
extern u8 class_vtable_default_record[];
extern s16 extra_class_ids[];
extern s16 empty_class_ids[];
extern u8 extra_class_vtable_indices[];
extern u8 empty_class_vtable_indices[];

/* Returns the record of the moby's slot from the first or second list whose id matches, else the default record. */
u8 *moby_get_class_table(Moby *m)
{
    if (class_vtable_entries[0].key == -1) {
        return class_vtable_default_record;
    }
    if (extra_class_ids[m->class_slot] != m->class_id) {
        if (empty_class_ids[m->class_slot] != m->class_id) {
            return class_vtable_records;
        }
        return class_vtable_records + empty_class_vtable_indices[m->class_slot] * 32;
    }
    return class_vtable_records + extra_class_vtable_indices[m->class_slot] * 32;
}
