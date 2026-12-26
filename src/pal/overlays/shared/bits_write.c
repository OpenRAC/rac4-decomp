#include "common.h"
#include "names/pal/levels.h"

/* Writes the low bits of value, most significant bit first, at the bit cursor.
 * The matching C in rac3-decomp func_L39_0066EC58 informed the reconstruction.
 */
void bits_write(u8 *output, s32 value, s32 *cursor, s32 width)
{
    u8 bits_left = width;
    s32 byte_offset;
    s32 bit_offset;
    s32 available;
    u8 chunk_size;
    u8 dest_shift;
    u8 first_mask;
    s32 source_shift;

    byte_offset = *cursor / 8;
    bit_offset = *cursor % 8;
    output += byte_offset;
    available = 8 - bit_offset;

    if (bits_left > available) {
        chunk_size = available;
        dest_shift = 0;
    } else {
        chunk_size = bits_left;
        dest_shift = 8 - (bits_left + bit_offset);
    }

    *cursor += chunk_size;
    first_mask = 0xff >> (8 - chunk_size);
    source_shift = bits_left - chunk_size;
    bits_left = source_shift;
    *output = (*output & ~(first_mask << dest_shift))
            | ((first_mask & (value >> source_shift)) << dest_shift);

    while (bits_left != 0) {
        u8 byte_mask;

        ++output;
        if (bits_left > 8) {
            dest_shift = 0;
            chunk_size = 8;
        } else {
            chunk_size = bits_left;
            dest_shift = 8 - bits_left;
        }

        *cursor += chunk_size;
        byte_mask = 0xff >> (8 - chunk_size);
        source_shift = bits_left - chunk_size;
        bits_left = source_shift;
        *output = (*output & ~(byte_mask << dest_shift))
                | ((byte_mask & (value >> source_shift)) << dest_shift);
    }
}
