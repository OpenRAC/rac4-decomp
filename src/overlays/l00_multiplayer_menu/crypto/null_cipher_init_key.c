#include "common.h"
#include "names/levels.h"

/* Clear the two words at 0x74 and 0x78 of the given object. */
void null_cipher_init_key(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x78)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x74)) = 0;
}
