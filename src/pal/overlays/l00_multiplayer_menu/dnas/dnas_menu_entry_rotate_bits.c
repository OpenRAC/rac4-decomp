/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 crypto_id_not_listed(s32 offset, s32 count, const s32 *excluded);

/* Rotates every word before `end` right by 13 bits, except the listed offsets from `base`.
   Returns 0. */
s32 dnas_menu_entry_rotate_bits(s32 address, s32 end, s32 base, s32 skip_count, const s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 13) & 0x7FFFF) | (((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}

/* Rotates every word before `end` right by one byte, except the listed offsets from `base`.
   Returns 0. */
s32 dnas_menu_entry_rotate_byte(s32 address, s32 end, s32 base, s32 skip_count, const s32 *skip_offsets)
{
    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 8) & 0xFFFFFF) | (((u32)word << 24) & 0xFF000000);
        }
    }
    return 0;
}
