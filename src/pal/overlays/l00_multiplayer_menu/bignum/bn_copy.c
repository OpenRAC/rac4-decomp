/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_big_integer.h"
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern PalBigInteger *bn_expand(PalBigInteger *, s32);
extern void *libc_memset(void *, s32, u32);
extern void *libc_memcpy(void *, const void *, u32);

/* Copy the limbs and sign into an existing integer, growing it as needed. */
PalBigInteger *bn_copy(PalBigInteger *destination, const PalBigInteger *source) {
    if (destination == source) {
        return destination;
    }
    /* Distinct inputs must point to live integers. */
    if (source->count > destination->capacity) {
        if (bn_expand(destination, source->count) == 0) {
            return 0;
        }
    } else if (destination == 0) {
        return 0;
    }

    libc_memcpy(destination->words, source->words, source->count * sizeof(*source->words));
    destination->count = source->count;
    if (destination->count == 0 && destination->words != 0) {
        destination->words[0] = 0;
    }
    destination->negative = source->negative;
    return destination;
}

/* Zeroes a whole bignum struct, leaving an empty number. */
void bn_init(PalBigInteger *bn)
{
    libc_memset(bn, 0, sizeof(*bn));
}

extern u64 bn_div_words(u64, u64, u64);
extern u64 func_0012FE48(u64, u64);

/* Divides a bignum in place by a word, top word first, drops a zero top word and returns the
   remainder. */
u64 bn_div_word(PalBigInteger *value, u64 divisor)
{
    s32 count = value->count;
    s32 i;
    u64 remainder;

    if (count == 0) {
        return 0;
    }

    remainder = 0;
    for (i = count - 1; i >= 0; i--) {
        u64 word = value->words[i];
        u64 quotient = bn_div_words(remainder, word, divisor);
        remainder = word - func_0012FE48(quotient, divisor);
        value->words[i] = quotient;
    }

    if (value->count > 0 && value->words[value->count - 1] == 0) {
        value->count--;
    }
    return remainder;
}

extern s32 crypto_random_bytes(void *, s32, s32);
extern void *bn_bin2bn(u8 *, s32, void *);

/* Makes a random number of n bits: fills bytes from the random source, forces the top bit or two
   and optionally the low bit, and converts them to a bignum. Returns 1 on success. */
s32 bnrand(PalBigInteger *integer, void *stream, s32 bits, s32 leadingPair, s32 odd)
{
    s32 length = (bits + 7) / 8;
    s32 bit = (bits - 1) % 8;
    s32 readLength = length + 1;
    u32 topMask = 0xFFU << bit;
    u8 *bytes = crypto_malloc(readLength);
    s32 accepted = 0;

    if (bytes != NULL) {
        crypto_random_bytes(stream, (s32)bytes, readLength);
        if (leadingPair) {
            if (bit == 0) {
                bytes[0] = 1;
                if (length >= 2) {
                    bytes[1] |= 0x80;
                }
            } else {
                bytes[0] = (bytes[0] | (3U << (bit - 1))) & ~(topMask << 1);
            }
        } else {
            bytes[0] = (bytes[0] | (1U << bit)) & ~(topMask << 1);
        }
        if (odd) {
            bytes[length - 1] |= 1;
        }
        accepted = bn_bin2bn(bytes, length, integer) != NULL;
        libc_memset(bytes, 0, length);
        crypto_free(bytes);
    }
    return accepted;
}

extern u64 func_00130480(u64, u64);
extern u64 func_0012FEB0(u64, u64);

/* Use the Euclidean algorithm to compute the coefficient modulo the given word. */
u64 word_mod_inverse(u64 modulus)
{
    u64 previous;
    u64 current;
    u64 a;
    s32 sign;
    u64 b;

    previous = 0;
    a = modulus;
    current = 1;
    sign = -1;
    b = func_00130480(-modulus, modulus);

    while (b != 0) {
        u64 quotient = func_0012FEB0(a, b);
        u64 remainder;
        u64 coefficient;
        sign = -sign;
        remainder = func_00130480(a, b);
        a = b;
        coefficient = func_0012FE48(quotient, current) + previous;
        b = remainder;
        previous = current;
        current = coefficient;
    }
    if (sign < 0) {
        previous = modulus - previous;
    }
    if (a == 1) {
        return func_00130480(previous, modulus);
    }
    return 0;
}

extern const s8 bn_nibble_bit_lengths[];

/* Count the significant bits in a word using the nibble-width table. */
s32 BN_num_bits_word(u64 value)
{
    s32 shift;
    if ((value & 0xFFFFFFFF00000000UL) != 0) {
        if ((value & 0xFFFF000000000000UL) != 0) {
            shift = (value & 0xFF00000000000000UL) != 0 ? 56 : 48;
        } else {
            shift = (value & 0x0000FF0000000000UL) != 0 ? 40 : 32;
        }
    } else {
        if ((value & 0x00000000FFFF0000UL) != 0) {
            shift = (value & 0x00000000FF000000UL) != 0 ? 24 : 16;
        } else {
            shift = (value & 0x000000000000FF00UL) != 0 ? 8 : 0;
        }
    }
    value >>= shift;
    if ((value & 0xF0) != 0) {
        return bn_nibble_bit_lengths[(s32)(value >> 4)] + shift + 4;
    }
    return bn_nibble_bit_lengths[(s32)value] + shift;
}

/* Returns the given bit of a big integer, or 0 when the index is out of range. */
u64 BN_is_bit_set(const PalBigInteger *integer, s32 bit)
{
    s32 index;
    s32 position;
    if (bit >= 0) {
        index = bit / 64;
        position = bit % 64;
        if (index < integer->count) {
            goto found;
        }
    }
    return 0;
found:
    return (integer->words[index] >> position) & 1;
}

/* Returns 0. */
s32 func_L00_005475C0(void)
{
    return 0;
}
