#include "common.h"
#include "names/levels.h"

/* Returns the first word of the object. */
s32 pem_cipher_info_get_cipher(void *object) {
    return *(s32 *)((u8 *)object + 0);
}
