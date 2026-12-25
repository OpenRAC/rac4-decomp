#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 null_cipher_method[];

/* Returns the pass-through cipher descriptor. */
void *evp_enc_null(void) {
    return null_cipher_method;
}
