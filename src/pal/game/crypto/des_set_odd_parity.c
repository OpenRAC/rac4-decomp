/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Sets the low bit of each of 8 key bytes so that every byte has an odd number of set bits. */
void des_set_odd_parity(u8 *key)
{
    u32 i;
    u32 bit;
    u32 set_bits;
    u8 byte;

    for (i = 0; i < 8; i++) {
        set_bits = 0;
        byte = key[i];
        for (bit = 0x80; bit >= 2; bit >>= 1) {
            if (byte & bit) {
                set_bits++;
            }
        }
        if (set_bits & 1) {
            key[i] &= 0xFE;
        } else {
            key[i] |= 1;
        }
    }
}
