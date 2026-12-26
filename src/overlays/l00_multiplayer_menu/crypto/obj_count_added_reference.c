#include "common.h"
#include "names/levels.h"

// Increment +0x8 of the object at +0x4.

typedef struct AddedObject {
    char _p0[0x8];
    s32 reference_count;
} AddedObject;

typedef struct AddedObjectEntry {
    char _p0[0x4];
    AddedObject * f4;
} AddedObjectEntry;

/* Counts one more index entry that refers to the added object. */
void obj_count_added_reference(AddedObjectEntry *added) {
    added->f4->reference_count++;
}
