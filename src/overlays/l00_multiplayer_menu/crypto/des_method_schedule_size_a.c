#include "common.h"
#include "names/levels.h"

/* Method that stores 0x80, the size of one DES key schedule, and returns 0. */
s32 des_method_schedule_size_a(s32 *size_out) {
    *size_out = 0x80;
    return 0;
}
