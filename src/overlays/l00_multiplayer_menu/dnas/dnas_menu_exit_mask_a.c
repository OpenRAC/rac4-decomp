/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_id_not_listed(s32, s32, s32 *);

/* XORs every word before `end`, except the listed offsets from `base`, with 0x09F8ED17. Returns
   0. */
s32 dnas_menu_exit_mask_a(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    while (address < end) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(u32 *)address ^= 0x09F8ED17;
        }
        address += sizeof(u32);
    }
    return 0;
}
