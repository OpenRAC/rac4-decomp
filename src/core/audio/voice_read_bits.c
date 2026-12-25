#include "common.h"
#include "names/core.h"

typedef struct {
    u8 *base;
    u16 limit;
    u16 pad6;
    u16 *pos;
    u8 *bitp;
} BitReader;

/* Reads bit_count bits from a circular byte buffer into out, advancing the byte position and bit offset. */
void voice_read_bits(BitReader *reader, u8 *out, s32 bit_count) {
    u16 *byte_pos = reader->pos;
    u8 *bit_offset = reader->bitp;
    u16 limit = reader->limit;
    s32 mask = (1 << bit_count) - 1;
    s32 bit = *bit_offset;
    u8 *cursor = reader->base + *byte_pos;
    s32 total = bit + bit_count;
    s32 rest;

    if ((total >> 3) != 0) {
        rest = 8 - bit;
        *out = *cursor >> bit;
        cursor++;
        *byte_pos += 1;
        if (*byte_pos >= limit) {
            *byte_pos = 0;
            cursor = reader->base;
        }
        total -= 8;
        *out |= (*cursor & (mask >> rest)) << rest;
    } else {
        *out = (*cursor >> bit) & mask;
        if (total == 8) {
            total = 0;
            *byte_pos += 1;
            if (*byte_pos >= limit) {
                *byte_pos = 0;
            }
        }
    }
    *bit_offset = total;
}
