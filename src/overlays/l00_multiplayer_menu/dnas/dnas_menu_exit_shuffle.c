/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_004BDC08, func_L39_004BD5B8, func_L39_004BD658, func_L39_004BD6F8, func_L39_004BD7A8, func_L39_004BD858, func_L39_004BD930, func_L39_004BD9F0, func_L39_004BDAF0. */
#include "common.h"
#include "names/levels.h"

typedef s32 (*PalMenuWordTransform)(s32, s32, s32, s32, s32 *);

extern s32 crypto_id_not_listed(s32, s32, s32 *);

/* Reorders the bytes of every word before `end`, except the listed offsets from `base`. Returns
   0. */
s32 dnas_menu_exit_shuffle(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += sizeof(u32)) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((s32)((u32)word << 16) & 0x00FF0000) | ((word >> 8) & 0xFF) |
                             ((s32)((u32)word << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
        }
    }
    return 0;
}

/* Rotates every word before `end` left by 13 and XORs it with 0x09F8ED17, except the listed
   offsets. Returns 0. */
s32 dnas_menu_exit_rotate_mask(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += sizeof(u32)) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 word = *(u32 *)address;
            *(u32 *)address = (((word << 13) & 0xFFFFE000) | (word >> 19)) ^ 0x09F8ED17;
        }
    }
    return 0;
}

/* Rotates every word before `end` left by 8, XORs it with 0xA95128C3 and reorders its bytes,
   except the listed offsets. Returns 0. */
s32 dnas_menu_exit_byte_mix(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += sizeof(u32)) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 word = *(u32 *)address;
            s32 mixed = ((word << 8) & 0xFFFFFF00) | (word >> 24);
            mixed ^= 0xA95128C3;
            *(s32 *)address = ((s32)((u32)mixed << 16) & 0x00FF0000) | ((mixed >> 8) & 0xFF) |
                             ((s32)((u32)mixed << 8) & 0xFF000000) | ((mixed >> 16) & 0xFF00);
        }
    }
    return 0;
}
