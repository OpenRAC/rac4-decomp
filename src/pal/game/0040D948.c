/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0050FDC8. */
#include "common.h"

typedef struct {
    const u8 *payload;
    u32 length;
} EncodedField;

s32 func_0040D948__pal(u32 *consumed, s32 *tag, s32 *position, EncodedField *field, const u8 *bytes, u32 available)
{
    u32 offset;
    u32 cursor;
    const u8 *length_bytes;
    u8 next_tag;

    if (available == 0) {
        return 0x800;
    }
    *tag = bytes[0];
    *position = 0;
    if ((*tag & 0x1F) == 0x1F) {
        do {
            cursor = *position;
            if (available < cursor + 2) {
                return 0x800;
            }
            next_tag = bytes[cursor + 1];
            *position = cursor + 1;
        } while (next_tag & 0x80);
    }
    offset = *position;
    if (available < offset + 2) {
        return 0x800;
    }
    length_bytes = bytes + offset + 1;
    if ((s8)*length_bytes >= 0) {
        field->length = *length_bytes;
        *consumed = field->length + *position + 2;
        field->payload = bytes + offset + 2;
    } else if (*length_bytes == 0x80) {
        if (!(*tag & 0x20)) {
            return 0x801;
        }
        field->length = 0;
        field->payload = bytes + offset + 2;
        *consumed = 0;
    } else if (*length_bytes == 0x81) {
        if (available < offset + 3) {
            return 0x800;
        }
        field->length = length_bytes[1];
        *consumed = field->length + *position + 3;
        field->payload = bytes + offset + 3;
    } else if (*length_bytes == 0x82) {
        if (available < offset + 4) {
            return 0x800;
        }
        field->length = (length_bytes[1] << 8) | length_bytes[2];
        *consumed = field->length + *position + 4;
        field->payload = bytes + offset + 4;
    } else if (*length_bytes == 0x83) {
        if (available < offset + 5) {
            return 0x800;
        }
        field->length = (length_bytes[1] << 16) | (length_bytes[2] << 8) | length_bytes[3];
        *consumed = field->length + *position + 5;
        field->payload = bytes + offset + 5;
    } else if (*length_bytes == 0x84) {
        if (available < offset + 6) {
            return 0x800;
        }
        field->length = ((u32)length_bytes[1] << 24) | (length_bytes[2] << 16) |
                        (length_bytes[3] << 8) | length_bytes[4];
        *consumed = field->length + *position + 6;
        field->payload = bytes + offset + 6;
    } else {
        return 0x801;
    }
    if (available < *consumed) {
        return 0x800;
    }
    return 0;
}
