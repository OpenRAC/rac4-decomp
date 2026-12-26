#include "common.h"
#include "names/levels.h"

/* Returns the word at offset 0x18 of the structure. */
s32 ssl_get_want_state(void *object) {
    return *(s32 *)((u8 *)object + 24);
}
