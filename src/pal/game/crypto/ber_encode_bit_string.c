/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct { u8 *buf; u32 len; u8 bits; } Bits;
s32 asn1_item_list_add_copy(s32 *h, s32 a, s32 b, s32 c, s32 d);

/* Writes a bit string: a header byte holding the number of unused bits of the
   last byte, the whole bytes, then the last byte with its unused bits cleared. */
s32 ber_encode_bit_string(s32 *list, s32 a1, s32 descriptor, Bits *bits)
{
    u8 unused_bits;
    u8 last_byte;
    s32 tag;
    s32 error;

    unused_bits = bits->bits;
    if (bits->bits != 0 && (unused_bits >= 8 || bits->len == 0)) {
        return 0x804;
    }
    tag = a1 | 0x800;
    error = asn1_item_list_add_copy(list, tag, descriptor, (s32)&unused_bits, 1);
    if (error != 0) {
        return error;
    }
    if (unused_bits != 0) {
        if (bits->len >= 2) {
            error = asn1_item_list_add_copy(list, tag, descriptor, (s32)bits->buf, bits->len - 1);
            if (error != 0) {
                return error;
            }
        }
        last_byte = bits->buf[bits->len - 1] & (-1 << unused_bits);
        return asn1_item_list_add_copy(list, a1, descriptor, (s32)&last_byte, 1);
    }
    return asn1_item_list_add_copy(list, a1, descriptor, (s32)bits->buf, bits->len);
}
