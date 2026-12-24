/* cflags: @ee296 -O2 -G0 */
/* The modular exponentiation only matches when the two small number helpers are compiled in the same file. */
#include "common.h"

extern void *func_0011A370(void *, const void *, s32);
extern void *func_0011A518(void *, s32, s32);
extern void func_0011EAA0(const char *, s32, const char *);
extern u32 func_01EAD5D8(void *);
extern void func_01EAD840(void *, s32);
extern void func_01EADA78(void *, void *);
extern void func_01EADFBC(void *, void *, void *, void *, u32);
extern void (*D_001693C8)(void);
extern char D_00196608[];
extern char D_00196670[];
extern s32 func_01EACEF0(s32 *arg0);
extern void func_01EAD158(u8 *, u8 *, u32 *, u8 *);

/* Clears and initializes the record. */
void func_01EACEA0(s32 *p, s32 x)
{
    func_0011A518(p, 0, 0x200);
    p[0] = x;
}

s32 func_01EACEE0(s32 *arg0) {
    return (*arg0 ^ 1) & 1;
}

/* Modular exponentiation with Montgomery multiplication on 512-byte numbers. */
void func_01EAD368(u8 *out, u8 *base, u32 *exp, u8 *mod)
{
    u8 r[0x200];
    u8 t[0x200];
    u32 shift;
    u32 n;
    u32 i;
    u32 bit = 1;
    u32 m0;
    u32 w;
    u32 inv;

    shift = func_01EAD5D8(mod);
    n = func_01EAD5D8(exp);
    if (func_01EACEF0((s32 *)mod) != 0) {
        func_0011EAA0(D_00196608, 0x5D9, D_00196670);
        func_0011A370(out, mod, 0x200);
        return;
    }
    if (func_01EACEE0((s32 *)mod) != 0) {
        func_0011EAA0(D_00196608, 0x5E3, D_00196670);
        func_01EAD158(out, base, exp, mod);
        return;
    }
    inv = *(u32 *)mod;
    m0 = inv;
    inv += ((inv + 2) & 4) << 1;
    inv *= 2 - m0 * inv;
    inv *= 2 - m0 * inv;
    inv *= 2 - m0 * inv;
    func_0011A370(r, base, 0x200);
    func_01EAD840(r, shift);
    inv = -inv;
    func_01EADA78(r, mod);
    if (n == 0) {
        func_01EACEA0((s32 *)out, 1);
    } else {
        n--;
        func_0011A370(t, r, 0x200);
        bit <<= n & 31;
        i = n;
        w = i >> 5;
        if (i != 0) {
            u32 *p = (u32 *)(w * 4 + (u32)exp);
            do {
                bit >>= 1;
                if (bit == 0) {
                    bit = 0x80000000;
                    p--;
                }
                func_01EADFBC(t, t, t, mod, inv);
                if (bit & *p) {
                    func_01EADFBC(t, t, r, mod, inv);
                }
                if (D_001693C8) {
                    D_001693C8();
                }
            } while (--i != 0);
        }
        func_01EACEA0((s32 *)r, 1);
        func_01EADFBC(t, t, r, mod, inv);
        func_0011A370(out, t, 0x200);
    }
}
