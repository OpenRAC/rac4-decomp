/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 2/508 (1 words differ).
 * First differing word at +0x104.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EAD158 nonmatching/pal/net/func_01EAD158.c --diff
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

void func_01EAD158(s32 *out, s32 *value, u32 *bits, s32 *divisor) {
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
    func_01EACEA0(scale, 1);
    --bit_length;
    func_01EAD840(scale, shift);
    func_01EAD840(scale, shift);
    func_01EADA00(scale, divisor);
    func_01EAD020((u8 *)scale, (u8 *)divisor, scale, (u8 *)accum);
    func_01EACF60((u32 *)scale, 1);
    func_01EACFC0(accum, value, (s32)divisor);

    mask <<= bit_length & 31U;
    i = bit_length;
    word = i >> 5;
    if (i != 0) {
        bits = bits + word;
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
