/* cflags: @ee296 -O2 -G0 */
#include "common.h"

void func_00408598__pal(u8 *key)
{
    u32 i;
    u32 bit;
    u32 ones;
    u8 byte;

    for (i = 0; i < 8; i++) {
        ones = 0;
        byte = key[i];
        for (bit = 0x80; bit >= 2; bit >>= 1) {
            if (byte & bit) {
                ones++;
            }
        }
        if (ones & 1) {
            key[i] &= 0xFE;
        } else {
            key[i] |= 1;
        }
    }
}
