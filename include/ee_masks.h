#ifndef EE_MASKS_H
#define EE_MASKS_H

#include "common.h"

/* Preserve signed ordering when the fraction mask is a comparison bound. */
#define EE_F32_SIGN_MASK 0x80000000U
#define EE_F32_EXPONENT_MASK 0x7F800000U
#define EE_F32_FRACTION_MASK ((s32)~(EE_F32_SIGN_MASK | EE_F32_EXPONENT_MASK))

/* Scalar MTC1 uses a word, including after replacing an exponent. */
static __inline__ f32 ee_f32_from_bits(u32 word) {
    union { u32 bits; f32 value; } result;
    result.bits = word;
    return result.value;
}

/* 'bit' is a zero-based flag position in a 32-bit field. */
static __inline__ u32 ee_set_flag(u32 flags, unsigned bit) {
    return flags | (1U << bit);
}

#endif
