#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern int class_vtable_entries[];
extern unsigned char class_vtable_default_record[];
extern unsigned char class_vtable_records[];
extern unsigned char moby_class_slot[];
extern short extra_class_ids[];
extern unsigned char extra_class_vtable_indices[];
extern unsigned char empty_class_vtable_indices[];
/* Select a record from the active table. */
unsigned char *class_vtable_table_lookup(int index) {
    int slot;
    if (class_vtable_entries[0] == -1) return class_vtable_default_record;
    slot = moby_class_slot[index];
    if (slot == 255) return class_vtable_records;
    if (extra_class_ids[slot] != index) return class_vtable_records + empty_class_vtable_indices[slot] * 32;
    return class_vtable_records + extra_class_vtable_indices[slot] * 32;
}
