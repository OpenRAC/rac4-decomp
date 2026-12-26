#include "common.h"
#include "names/levels.h"

// Store value at +0x10, clearing +0x8 when it changes.

typedef struct PointerStack {
    char _p0[0x8];
    s32 is_sorted;
    char _pC[0x10 - 0xC];
    s32 compare;
} PointerStack;

/* Stores a value at offset 0x10 of an object, first clearing the word at 0x8 if the value
   changes. */
void sk_compare_func_install(PointerStack *object, s32 value) {
    if (object->compare != value) {
        object->is_sorted = 0;
    }
    object->compare = value;
}
