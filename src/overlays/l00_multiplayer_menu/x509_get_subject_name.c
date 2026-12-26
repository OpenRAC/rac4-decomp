#include "common.h"
#include "names/levels.h"

/* Returns the word at offset 0x14 of the object pointed to at offset 4. */
s32 x509_get_subject_name(u8 *object) {
    return *(s32 *)(*(u8 **)(object + 4) + 0x14);
}
