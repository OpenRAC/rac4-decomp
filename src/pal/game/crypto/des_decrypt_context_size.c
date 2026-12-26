#include "common.h"
#include "names/pal/game.h"

/* Writes 0x80 to *size_out and returns 0. */
s32 des_decrypt_context_size(s32 *arg0) {
    *arg0 = 0x80;
    return 0;
}
