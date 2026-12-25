/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_id_not_listed(s32, s32, s32);

/* XORs every word before `end`, except the listed offsets from `base`, with 0xA95128C3. Returns
   0. */
s32 dnas_menu_exit_mask_b(s32 address, s32 end, s32 base, s32 skip_count, s32 skip_offsets) {
    for (; address < end; address += 4) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(s32 *)address = *(s32 *)address ^ 0xA95128C3;
        }
    }
    return 0;
}
