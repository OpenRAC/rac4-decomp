#include "common.h"

/* Returns the word at offset 0x34 of the object. */
s32 func_L00_00540E58(void *object) {
    return *(s32 *)((u8 *)object + 52);
}
