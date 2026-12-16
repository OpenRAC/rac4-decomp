/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 107/620 (47 words differ).
 * First differing words at +0x4, +0x8, +0xC, +0x10.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EAD368 nonmatching/pal/net/func_01EAD368.c --diff
 */
#include "common.h"

extern u32 func_01EAD5D8(void *);
extern int func_01EACEF0(s32 *);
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

void func_01EAD368(s32 *out, s32 *value, u32 *bits, s32 *divisor)
{
    s32 source[128];
    s32 accum[128];
    u32 mask = 1;
    u32 width = func_01EAD5D8(divisor);
    s32 count = (s32)func_01EAD5D8(bits);
    u32 inverse;
    u32 low;
    u32 i;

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
    i = --count;
    func_0011A370(accum, source, 0x200);

    mask <<= (u32)count & 31U;
    bits += i >> 5;
    if (i != 0) {

        do {
            mask >>= 1;
            if (mask == 0) {
                mask = 0x80000000U;
                bits--;
            }
            func_01EADFBC(accum, accum, accum, divisor, inverse);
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
