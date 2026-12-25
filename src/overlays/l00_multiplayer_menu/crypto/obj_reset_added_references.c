#include "common.h"
#include "names/levels.h"

// Clear +0x8 and set bits 0xD of +0x14 in the object at +0x4.

typedef struct Type2 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x14 - 0xC];
    s32 f14;
} Type2;

typedef struct Type1 {
    char _p0[0x4];
    Type2 * f4;
} Type1;

/* Clears the added object's reference count and marks its strings and data for freeing. */
void obj_reset_added_references(Type1 *added) {
    added->f4->f8 = 0;
    added->f4->f14 |= 0xD;
}
