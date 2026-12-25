#include "common.h"
#include "names/core.h"

typedef struct {
    u8 *base;
    u16 limit;
    u16 pad6;
    s32 pad8;
    s32 padC;
    u16 *pos;
    u8 *bitp;
} BitWriter;

/* Appends the low bit_count bits of value to a circular byte buffer, tracking the byte position and bit
   offset. */
void voice_write_bits(BitWriter *writer, s16 value, s32 bit_count) {
    u16 *byte_pos = writer->pos;
    u8 *bit_offset = writer->bitp;
    u16 limit = writer->limit;
    u8 *cursor = writer->base + *byte_pos;
    s32 sum;
    u8 total;

    if (*bit_offset == 0) {
        *cursor = value;
    } else {
        *cursor |= value << *bit_offset;
    }
    sum = *bit_offset + bit_count;
    *bit_offset = sum;
    total = sum;
    if (total >= 9) {
        cursor++;
        *byte_pos += 1;
        if (*byte_pos >= limit) {
            *byte_pos = 0;
            cursor = writer->base;
        }
        *cursor = value >> (8 - (*bit_offset - bit_count));
        *bit_offset -= 8;
    } else if (total == 8) {
        *bit_offset = 0;
        *byte_pos += 1;
        if (*byte_pos >= limit) {
            *byte_pos = 0;
        }
    }
}
