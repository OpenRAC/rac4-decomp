/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern u32 bit_length_of_bytes(s32, s32);

/* Stores 0x40 in *size, or returns 7 when the number in the input exceeds 2048 bits. */
s32 alg_check_size_limit(s32 *size, s32 *number)
{
    if (bit_length_of_bytes(number[0], number[1]) > 0x800) {
        return 7;
    }
    *size = 0x40;
    return 0;
}
