#include "common.h"
#include "names/levels.h"

/* Stores 0x80 (the size of one DES key schedule) in *out and returns 0. */
s32 des_method_decrypt_schedule_size(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
