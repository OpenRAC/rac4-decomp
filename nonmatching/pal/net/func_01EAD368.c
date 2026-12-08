/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: BYTES 128/620 (65 words differ).
 *
 * Retain p4.c. BYTES 128/620, 65 words, eight variants. Shifting at the top of the do/while
 * and separating the seed from the inverse reproduce the branch-likely and the EE multiply
 * kernels. Prologue save allocations, assertion load order, and the block around the second
 * reduction call still differ. The stock positional audit finds 20/23 targets, with three
 * displaced references and no unresolved symbols. The two diagnostics load native PAL
 * addresses 00196688 and 001966F0. The optional indirect target at 00169448 is checked for
 * null, but the provider lifetime and no-argument declaration remain unverified. A firm
 * provider contract and the retail saved-register allocation are needed before adoption. The
 * inputs and output must cover live 0x200-byte spans.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EAD368 nonmatching/pal/net/func_01EAD368.c --diff
 */
#include "common.h"

extern u32 func_01EAD5D8(void *);
extern s32 func_01EACEF0(s32 *);
extern s32 func_01EACEE0(s32 *);
extern void func_01EACEA0(s32 *, s32);
extern void func_01EAD840(void *, s32);
extern void func_01EADA78(void *, s32 *);
extern void func_01EAD158(s32 *, s32 *, u32 *, s32 *);
extern void func_01EADFBC(s32 *, s32 *, s32 *, s32 *, u32);
extern void *func_0011A370(void *, const void *, u32);
extern void func_0011EAA0(char *, s32, char *);
extern char D_00196688[];
extern char D_001966F0[];
extern void (*D_00169448)(void);

/* Accumulates modular products for the selected bits using the odd-divisor kernel. */
void func_01EAD368(s32 *out, s32 *value, u32 *bits, s32 *divisor)
{
    s32 source[128];
    s32 accum[128];
    u32 width = func_01EAD5D8(divisor);
    s32 count = (s32)func_01EAD5D8(bits);
    u32 mask = 1;
    u32 inverse;
    u32 low;
    u32 i;
    s32 *product;

    if (func_01EACEF0(divisor)) {
        func_0011EAA0(D_00196688, 0x5D9, D_001966F0);
        func_0011A370(out, divisor, 0x200);
        return;
    }
    if (func_01EACEE0(divisor)) {
        func_0011EAA0(D_00196688, 0x5E3, D_001966F0);
        func_01EAD158(out, value, bits, divisor);
        return;
    }
    inverse = (u32)divisor[0];
    low = inverse;
    inverse += ((inverse + 2U) & 4U) << 1;
    inverse *= 2U - low * inverse;
    inverse *= 2U - low * inverse;
    inverse *= 2U - low * inverse;
    func_0011A370(source, value, 0x200);
    func_01EAD840(source, width);
    func_01EADA78(source, divisor);
    inverse = 0U - inverse;
    if (count == 0) {
        func_01EACEA0(out, 1);
        return;
    }
    count--;
    func_0011A370(accum, source, 0x200);
    i = (u32)count;
    mask <<= (u32)count & 31U;
    if (i != 0) {
        bits += i >> 5;
        product = accum;
        do {
            mask >>= 1;
            if (mask == 0) {
                mask = 0x80000000U;
                bits--;
            }
            func_01EADFBC(product, product, product, divisor, inverse);
            if (mask & *bits)
                func_01EADFBC(accum, accum, source, divisor, inverse);
            if (D_00169448)
                D_00169448();
        } while (--i != 0);
    }
    func_01EACEA0(source, 1);
    func_01EADFBC(accum, accum, source, divisor, inverse);
    func_0011A370(out, accum, 0x200);
}
