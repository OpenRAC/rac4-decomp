#include "common.h"
#include "names/levels.h"

/* Returns the word at offset 8 of the structure. */
s32 evp_md_get_size(void *object) {
    return *(s32 *)((u8 *)object + 8);
}
