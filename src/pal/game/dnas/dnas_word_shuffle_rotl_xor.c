/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

s32 dnas_offset_not_listed_c(s32 a0, s32 a1, s32 a2);

/* Shuffles the bytes of each word in [address, end), rotates it left by 13 and then 8 bits and
   XORs it with 0x09F8ED17. Words whose offset from base is in the skip list are left as they
   are. Returns 0. */
s32 dnas_word_shuffle_rotl_xor(s32 address, s32 end, s32 base, s32 skip_count, s32 skip_offsets) {
    for (; address < end; address += 4) {
        if (dnas_offset_not_listed_c(address - base, skip_count, skip_offsets) > 0) {
            s32 word = *(s32 *)address;
            s32 shuffled = ((word << 16) & 0xFF0000) | ((word >> 8) & 0xFF) | ((word << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
            s32 rotated = ((shuffled << 13) & -0x2000) | ((u32)shuffled >> 19);
            *(s32 *)address = (((rotated << 8) & -0x100) | ((u32)rotated >> 24)) ^ 0x09F8ED17;
        }
    }
    return 0;
}
