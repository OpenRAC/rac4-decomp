/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    u32 length;
    s32 tag;
    u8 *data;
} PalMenuEncodedData;

typedef struct {
    const u8 *bytes;
    u32 length;
} MenuRecordPayload;

s32 ber_read_header(u32 *size, s32 *tag, s32 *tagEnd, MenuRecordPayload *payload, const u8 *record, u32 remaining);
s32 der_find_set_insert_offset(s32 *moved, u8 *a, u32 n, u8 *b, u32 m);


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
