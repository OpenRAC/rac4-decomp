#include "common.h"
#include "names/levels.h"

/* Returns a cipher's IV length, the word at +0xC. */
s32 evp_cipher_iv_length(void *cipher) {
    return *(s32 *)((u8 *)cipher + 12);
}
