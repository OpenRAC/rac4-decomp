/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 532 / disc 508. Zero-exponent handling retained.
 *
 * The earlier p5.c requires a positive exponent whenever the divisor shortcut does not return. BYTES 3/508, two instruction words, eight variants. The independent starting-word calculation and shifting at the top of the do/while restore the loop entry and BNEL delay slot. At +0xEC GCC selects the copied count in $s2 rather than the original in $s0. At +0x104 the commutative ADDU source operands exchange places. Equivalent pointer expressions and a register-move profile change did not restore retail. The sole PAL main placement resolves all 21 direct call relocations (p5.proof.json). The caller must pass four live 0x200-byte word buffers with any output aliasing within the guarantees of the retail copy helper. The higher-level 01EAD368 caller passes these interfaces in the expected registers. A future exact attempt should preserve the existing treatment of overlapping kernel outputs and verify the unmatched helpers' eventual typed definitions.
 *
 *
 * Follow-up review
 *
 * The earlier p5.c reported BYTES 3/508 at +0xEC and +0x104. Its existing proof checks all 21 direct relocations at the sole PAL placement. The new arm compiled p1.c (SIZE 532/508), keeping the bit length immutable and deriving the initial mask operand and loop index separately. GCC still merged the two values at ANDI and emitted the same reversed ADDU sources. The other structure changes reflect the zero-bit guard and its return path.
 *
 * An all-zero exponent can make 01EAD5D8 return zero. The known direct caller 01EAD368 checks the zero and even cases of the divisor but does not check the exponent before dispatching to this fallback. Its own caller 01EAE638 copies the exponent argument and zero-fills the remaining bytes; no nonzero invariant was established. The old candidate's unsigned index would wrap after subtracting one and make the word pointer arithmetic invalid for that input. The new candidate handles it as the value one for the nonzero even-divisor fallback. For a faithful exact candidate, establish the supported caller invariant or retain the defined handling separately. No genuine aliasing distinction exists between the original and copied automatic scalar counts, and prior pointer spellings exhausted the operand-order hypothesis. No additional allocator-only changes attempted.
 *
 * Use the zero-exponent draft for reproduction. The earlier p5 removed the guard and only applies when the exponent bit length is strictly positive, or when the earlier divisor shortcut returns. Its 3/508-byte result is historical and does not establish a nonzero-exponent caller invariant.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EAD158 nonmatching/pal/net/func_01EAD158.c --diff
 */
#include "common.h"

extern u32 func_01EAD5D8(void *);
extern s32 func_01EACEF0(s32 *);
extern void func_01EACEA0(s32 *, s32);
extern void func_01EAD840(void *, s32);
extern void func_01EAD714(void *, s32);
extern void func_01EADA00(void *, void *);
extern void func_01EADA78(void *, s32 *);
extern void func_01EAD020(u8 *, u8 *, s32 *, u8 *);
extern void func_01EACF60(u32 *, u32);
extern void func_01EACFC0(void *, const void *, s32);
extern void func_01EADE5C(s32 *, s32 *, s32 *);
extern void func_01EADF8C(s32 *, s32 *, s32 *, s32 *);
extern void *func_0011A370(void *, const void *, u32);

/* Accumulates the selected products and reduces them against the divisor. */
void func_01EAD158(s32 *out, s32 *value, u32 *bits, s32 *divisor)
{
    s32 accum[128];
    s32 scale[128];
    s32 temp[128];
    u32 bit_length = func_01EAD5D8(bits);
    u32 shift = func_01EAD5D8(divisor);
    u32 mask = 1;
    u32 i;
    u32 word;

    if (func_01EACEF0(divisor)) {
        func_0011A370(out, divisor, 0x200);
        return;
    }
    if (bit_length == 0) {
        func_01EACEA0(out, 1);
        return;
    }
    func_01EACEA0(scale, 1);
    i = bit_length - 1;
    func_01EAD840(scale, shift);
    func_01EAD840(scale, shift);
    func_01EADA00(scale, divisor);
    func_01EAD020((u8 *)scale, (u8 *)divisor, scale, (u8 *)accum);
    func_01EACF60((u32 *)scale, 1);
    func_01EACFC0(accum, value, (s32)divisor);
    mask <<= (bit_length - 1) & 31U;
    word = i >> 5;
    if (i != 0) {
        bits = word + bits;
        do {
            mask >>= 1;
            if (mask == 0) {
                mask = 0x80000000U;
                bits--;
            }
            func_01EADE5C(temp, accum, accum);
            func_0011A370(accum, temp, 0x200);
            func_01EAD714(temp, shift);
            func_01EADE5C(temp, temp, scale);
            func_01EAD714(temp, shift);
            func_01EADE5C(temp, temp, divisor);
            func_01EADA00(accum, temp);
            func_01EADA78(accum, divisor);
            if (mask & *bits)
                func_01EADF8C(accum, accum, value, divisor);
        } while (--i != 0);
    }
    func_0011A370(out, accum, 0x200);
}
