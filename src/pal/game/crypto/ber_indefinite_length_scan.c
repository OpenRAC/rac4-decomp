/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_encoded_data.h"
#include "names/pal/game.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_0050D4C0. */
s32 ber_indefinite_length_scan(u32 *consumed, const u8 *record, u32 available)
{
    MenuRecordPayload field;
    s32 tag;
    s32 header;
    u32 nested;
    u32 offset;
    u32 headerSize;
    s32 result;

    result = ber_read_header(consumed, &tag, &header, &field, record, available);
    if (result != 0) {
        return result;
    }
    if (*consumed != 0) {
        return result;
    }
    offset = 0;
    headerSize = header + 4;
    while (field.bytes[offset] != 0 || field.bytes[offset + 1] != 0) {
        result = ber_indefinite_length_scan(&nested, field.bytes + offset, available - (offset + headerSize));
        if (result != 0) {
            return result;
        }
        offset += nested;
    }
    *consumed = offset + headerSize;
    return 0;
}
