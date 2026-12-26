/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void rt_integer_init(s32 *p, s32 x);
extern s32 rt_integer_zero(s32 *arg0);
extern void rt_integer_add_word(u32 *p, u32 add);
extern void rt_integer_modulo_copy(void *out,const void *in,s32 x);
extern void rt_integer_divide(u8 *arg0, u8 *arg1, s32 *arg2, u8 *arg3);
extern u32 rt_integer_bit_count(void *);
extern void rt_integer_shift_right(void *, s32);
extern void rt_integer_shift_left(void *, s32);
extern void rt_integer_subtract(void *, void *);
extern void rt_integer_modulo(void *,s32);
extern void rt_integer_multiply(void *, void *, void *);
extern void rt_integer_multiply_modulo(void *, void *, void *, void *);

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

    n = rt_integer_bit_count(exp);
    shift = rt_integer_bit_count(mod);
    if (rt_integer_zero((s32 *)mod) != 0) {
        libc_memcpy(out, mod, 0x200);
        return;
    }
    rt_integer_init((s32 *)t, 1);
    n--;
    rt_integer_shift_left(t, shift);
    rt_integer_shift_left(t, shift);
    rt_integer_subtract(t, mod);
    rt_integer_divide(t, mod, (s32 *)t, r);
    rt_integer_add_word((u32 *)t, 1);
    rt_integer_modulo_copy(r, base, (s32)mod);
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
            rt_integer_multiply(u, r, r);
            libc_memcpy(r, u, 0x200);
            rt_integer_shift_right(u, shift);
            rt_integer_multiply(u, u, t);
            rt_integer_shift_right(u, shift);
            rt_integer_multiply(u, u, mod);
            rt_integer_subtract(r, u);
            rt_integer_modulo(r, (s32)mod);
            if (bit & *p) {
                rt_integer_multiply_modulo(r, r, base, mod);
            }
        } while (--i != 0);
    }
    libc_memcpy(out, r, 0x200);
}
