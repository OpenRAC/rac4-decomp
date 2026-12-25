/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0050FDC8. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    const u8 *data;
    u32 length;
} BerContent;

/* Reads the identifier and length of one BER element: stores the first identifier byte, the
   offset of the last one, the content, and the total size (0 for indefinite length). Returns 0,
   0x800 when more bytes are needed or 0x801 for a bad length. */
s32 ber_read_header(u32 *size, s32 *identifier, s32 *identifier_end, BerContent *content, const u8 *bytes, u32 available)
{
    u32 last;
    u32 cursor;
    const u8 *length_field;
    u8 next_tag;

    if (available == 0) {
        return 0x800;
    }
    *identifier = bytes[0];
    *identifier_end = 0;
    if ((*identifier & 0x1F) == 0x1F) {
        do {
            cursor = *identifier_end;
            if (available < cursor + 2) {
                return 0x800;
            }
            next_tag = bytes[cursor + 1];
            *identifier_end = cursor + 1;
        } while (next_tag & 0x80);
    }
    last = *identifier_end;
    if (available < last + 2) {
        return 0x800;
    }
    length_field = bytes + last + 1;
    if ((s8)*length_field >= 0) {
        content->length = *length_field;
        *size = content->length + *identifier_end + 2;
        content->data = bytes + last + 2;
    } else if (*length_field == 0x80) {
        if (!(*identifier & 0x20)) {
            return 0x801;
        }
        content->length = 0;
        content->data = bytes + last + 2;
        *size = 0;
    } else if (*length_field == 0x81) {
        if (available < last + 3) {
            return 0x800;
        }
        content->length = length_field[1];
        *size = content->length + *identifier_end + 3;
        content->data = bytes + last + 3;
    } else if (*length_field == 0x82) {
        if (available < last + 4) {
            return 0x800;
        }
        content->length = (length_field[1] << 8) | length_field[2];
        *size = content->length + *identifier_end + 4;
        content->data = bytes + last + 4;
    } else if (*length_field == 0x83) {
        if (available < last + 5) {
            return 0x800;
        }
        content->length = (length_field[1] << 16) | (length_field[2] << 8) | length_field[3];
        *size = content->length + *identifier_end + 5;
        content->data = bytes + last + 5;
    } else if (*length_field == 0x84) {
        if (available < last + 6) {
            return 0x800;
        }
        content->length = ((u32)length_field[1] << 24) | (length_field[2] << 16) |
                        (length_field[3] << 8) | length_field[4];
        *size = content->length + *identifier_end + 6;
        content->data = bytes + last + 6;
    } else {
        return 0x801;
    }
    if (available < *size) {
        return 0x800;
    }
    return 0;
}
