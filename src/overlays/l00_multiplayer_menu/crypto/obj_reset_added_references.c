#include "common.h"
#include "names/levels.h"

// Clear +0x8 and set bits 0xD of +0x14 in the object at +0x4.

typedef struct AddedObject {
    char _p0[0x8];
    s32 reference_count;
    char _pC[0x14 - 0xC];
    s32 free_flags;
} AddedObject;

typedef struct AddedObjectEntry {
    char _p0[0x4];
    AddedObject * f4;
} AddedObjectEntry;

/* Clears the added object's reference count and marks its strings and data for freeing. */
void obj_reset_added_references(AddedObjectEntry *added) {
    added->f4->reference_count = 0;
    added->f4->free_flags |= 0xD;
}
