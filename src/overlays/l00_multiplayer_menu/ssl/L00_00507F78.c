#include "common.h"

// Store value at +0x10, clearing +0x8 when it changes.

typedef struct Type1 {
    char _p0[0x8];
    s32 f8;
    char _pC[0x10 - 0xC];
    s32 f10;
} Type1;

/* Stores a value at offset 0x10 of an object, first clearing the word at 0x8 if the value
   changes. */
void func_L00_00507F78(Type1 *object, s32 value) {
    if (object->f10 != value) {
        object->f8 = 0;
    }
    object->f10 = value;
}
