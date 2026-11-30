/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"

typedef struct {
    u64 *words;
    s32 count;
    s32 capacity;
    s32 negative;
    s32 flags;
} PalBigInteger;

extern PalBigInteger *func_L00_005382C8(PalBigInteger *, s32);
extern void *func_0011A518(void *, s32, u32);
extern void *func_0011A370(void *, const void *, u32);

/* Copy the limbs and sign into an existing integer, growing it as needed. */
PalBigInteger *func_L00_005388D0(PalBigInteger *destination, const PalBigInteger *source) {
    if (destination == source) {
        return destination;
    }
    /* Distinct inputs must point to live integers. */
    if (source->count > destination->capacity) {
        if (func_L00_005382C8(destination, source->count) == 0) {
            return 0;
        }
    } else if (destination == 0) {
        return 0;
    }

    func_0011A370(destination->words, source->words, source->count * sizeof(*source->words));
    destination->count = source->count;
    if (destination->count == 0 && destination->words != 0) {
        destination->words[0] = 0;
    }
    destination->negative = source->negative;
    return destination;
}

void func_L00_00538680(PalBigInteger *integer)
{
    func_0011A518(integer, 0, sizeof(*integer));
}

extern u64 func_L00_0053C1F0(u64, u64, u64);
extern u64 func_0012FE48(u64, u64);

/* Divide the limbs in place by one word and return the remainder. */
u64 func_L00_005395E0(PalBigInteger *value, u64 divisor)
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
        u64 quotient = func_L00_0053C1F0(remainder, word, divisor);
        remainder = word - func_0012FE48(quotient, divisor);
        value->words[i] = quotient;
    }

    if (value->count > 0 && value->words[value->count - 1] == 0) {
        value->count--;
    }
    return remainder;
}

extern s32 func_L00_005212C8(void *, s32, s32);
extern void *func_L00_00538590(u8 *, s32, void *);

/* Read a padded byte string and import its adjusted bits into an integer. */
s32 func_L00_0053C068(PalBigInteger *integer, void *stream, s32 bits, s32 leadingPair, s32 odd)
{
    s32 length = (bits + 7) / 8;
    s32 bit = (bits - 1) % 8;
    s32 readLength = length + 1;
    u32 topMask = 0xFFU << bit;
    u8 *bytes = func_L00_004FB1D8(readLength);
    s32 accepted = 0;

    if (bytes != NULL) {
        func_L00_005212C8(stream, (s32)bytes, readLength);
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
        accepted = func_L00_00538590(bytes, length, integer) != NULL;
        func_0011A518(bytes, 0, length);
        func_L00_004FB228(bytes);
    }
    return accepted;
}
