/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/game.h"

/* Writes 0x80 to *size_out and returns 0. */
s32 des_decrypt_context_size(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
