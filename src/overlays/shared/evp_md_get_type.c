#include "common.h"
#include "names/levels.h"

/* Returns the first word of the structure. */
s32 evp_md_get_type(void *object) {
    return *(s32 *)((u8 *)object + 0);
}
