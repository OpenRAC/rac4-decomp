#include "common.h"
#include "names/levels.h"

/* Returns the word at offset 4 of the object. */
s32 evp_md_get_pkey_type(void *object) {
    return *(s32 *)((u8 *)object + 4);
}
