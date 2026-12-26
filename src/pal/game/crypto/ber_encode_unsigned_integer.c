/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050DFA0. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 *data;
    u32 remaining;
} Cursor;

extern s32 asn1_item_list_add_copy(void *, u32, u32, u8 *, u32);
extern u8 asn1_zero_byte[];

/* Encodes a big-endian unsigned integer: drops leading zero bytes and adds one zero byte when
   the value is empty or its top bit is set. */
s32 ber_encode_unsigned_integer(void *list, u32 tag, u32 descriptor, const Cursor *value)
{
    Cursor digits;
    s32 result;

    digits = *value;
    while (digits.remaining && *digits.data == 0) {
        digits.remaining--;
        digits.data++;
    }
    if (!digits.remaining || (*digits.data & 0x80)) {
        result = asn1_item_list_add_copy(list, tag | 0x800, descriptor, asn1_zero_byte, 1);
        if (result)
            return result;
    }
    return asn1_item_list_add_copy(list, tag, descriptor, digits.data, digits.remaining);
}
