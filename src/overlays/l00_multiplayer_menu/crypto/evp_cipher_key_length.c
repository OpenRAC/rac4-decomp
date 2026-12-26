#include "common.h"
#include "names/levels.h"

/* Returns a cipher's default key length, the word at +8. */
s32 evp_cipher_key_length(void *cipher) {
    return *(s32 *)((u8 *)cipher + 8);
}
