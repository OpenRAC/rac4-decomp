/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/dnas/dnas_menu_entry_rotate_bits.c (056a284c). */
extern s32 alg_id_not_in_list(s32 offset, s32 count, const s32 *excluded);

/* Rotate each word right unless its byte offset is excluded. */
s32 dnas_entry_rotate_bits(s32 address, s32 end, s32 base, s32 count, const s32 *excluded) {
    for (; address < end; address += 4) {
        if (alg_id_not_in_list(address - base, count, excluded) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((word >> 13) & 0x7FFFF) | (((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}
