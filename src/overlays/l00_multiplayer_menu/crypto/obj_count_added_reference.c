#include "common.h"
#include "names/levels.h"

// Increment +0x8 of the object at +0x4.

typedef struct Type2 {
    char _p0[0x8];
    s32 f8;
} Type2;

typedef struct Type1 {
    char _p0[0x4];
    Type2 * f4;
} Type1;

/* Counts one more index entry that refers to the added object. */
void obj_count_added_reference(Type1 *added) {
    added->f4->f8++;
}
