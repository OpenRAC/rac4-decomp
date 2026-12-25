/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_id_not_listed(s32, s32, s32);

/* Rotates every word before `end` left by 13 bits, except the listed offsets from `base`.
   Returns 0. */
s32 dnas_menu_exit_rotate_bits(s32 address, s32 end, s32 base, s32 skip_count, s32 skip_offsets)
{
    u32 word;

    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            word = *(u32 *)address;
            *(u32 *)address = ((word << 13) & ~0x1FFF) | (word >> 19);
        }
    }
    return 0;
}
