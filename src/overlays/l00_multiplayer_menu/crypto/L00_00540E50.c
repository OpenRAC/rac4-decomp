#include "common.h"

/* Returns the word at offset 4 of the object. */
s32 func_L00_00540E50(void *object) {
    return *(s32 *)((u8 *)object + 4);
}
