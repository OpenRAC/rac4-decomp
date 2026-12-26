/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 data, length; } ByteString;
s32 asn1_item_list_add_copy(s32, s32, s32, s32, s32);
/* Encodes the bytes described by value as an item; does nothing when value is null or empty. */
s32 ber_encode_octets(s32 list, s32 tag, s32 descriptor, ByteString *value) {
    if (value == 0 || value->data == 0) {
        return 0;
    }
    return asn1_item_list_add_copy(list, tag, descriptor, value->data, value->length);
}
