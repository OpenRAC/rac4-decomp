/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void rt_integer_init(s32 *p, s32 x);
extern s32 rt_integer_zero(s32 *arg0);
extern void func_01EACF60(u32 *p, u32 add);
extern void func_01EACFC0(void *out,const void *in,s32 x);
extern void func_01EAD020(u8 *arg0, u8 *arg1, s32 *arg2, u8 *arg3);
extern u32 func_01EAD5D8(void *);
extern void func_01EAD714(void *, s32);
extern void func_01EAD840(void *, s32);
extern void func_01EADA00(void *, void *);
extern void func_01EADA78(void *,s32);
extern void func_01EADE5C(void *, void *, void *);
extern void func_01EADF8C(void *, void *, void *, void *);

/* Computes base to the power exp modulo mod on 512-byte integers, reducing with a precomputed
   quotient of mod. A zero modulus just copies mod to out. */
void rt_modular_power(u8 *out, u8 *base, u32 *exp, u8 *mod) {
    u8 r[0x200];
    u8 t[0x200];
    u8 u[0x200];
    u32 n;
    u32 shift;
    u32 i;
    u32 bit = 1;
    u32 w;

    n = func_01EAD5D8(exp);
    shift = func_01EAD5D8(mod);
    if (rt_integer_zero((s32 *)mod) != 0) {
        libc_memcpy(out, mod, 0x200);
        return;
    }
    rt_integer_init((s32 *)t, 1);
    n--;
    func_01EAD840(t, shift);
    func_01EAD840(t, shift);
    func_01EADA00(t, mod);
    func_01EAD020(t, mod, (s32 *)t, r);
    func_01EACF60((u32 *)t, 1);
    func_01EACFC0(r, base, (s32)mod);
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
            func_01EADE5C(u, r, r);
            libc_memcpy(r, u, 0x200);
            func_01EAD714(u, shift);
            func_01EADE5C(u, u, t);
            func_01EAD714(u, shift);
            func_01EADE5C(u, u, mod);
            func_01EADA00(r, u);
            func_01EADA78(r, (s32)mod);
            if (bit & *p) {
                func_01EADF8C(r, r, base, mod);
            }
        } while (--i != 0);
    }
    libc_memcpy(out, r, 0x200);
}
