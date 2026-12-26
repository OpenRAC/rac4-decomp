/* cflags: @ee296 -O2 -G0 */
/* The modular exponentiation only matches when the two small number helpers are compiled in the same file. */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memcpy(void *, const void *, s32);
extern void *libc_memset(void *, s32, s32);
extern void libc_assert_fail(const char *, s32, const char *);
extern u32 rt_integer_bit_count(void *);
extern void rt_integer_shift_left(void *, s32);
extern void rt_integer_modulo(void *, void *);
extern void rt_integer_montgomery_multiply(void *, void *, void *, void *, u32);
extern void (*rt_power_idle_hook)(void);
extern char rt_integer_diagnostic_source[];
extern char rt_modulus_diagnostic[];
extern s32 rt_integer_zero(s32 *arg0);
extern void rt_modular_power(u8 *, u8 *, u32 *, u8 *);

/* Sets the 512-byte integer p to the small value x. */
void rt_integer_init(s32 *number, s32 value)
{
    libc_memset(number, 0, 0x200);
    number[0] = value;
}

/* Returns 1 when the big integer is even. */
s32 rt_integer_even(s32 *number) {
    return (*number ^ 1) & 1;
}

/* Computes base to the power exp modulo mod on 512-byte integers with Montgomery multiplication,
   calling the optional hook between bits. An even modulus is handed to `rt_modular_power` and a zero
   one is copied to out. */
void rt_montgomery_power(u8 *out, u8 *base, u32 *exp, u8 *mod)
{
    u8 r[0x200];
    u8 t[0x200];
    u32 mod_bits;
    u32 exp_bits;
    u32 i;
    u32 bit = 1;
    u32 m0;
    u32 w;
    u32 mont_inverse;

    mod_bits = rt_integer_bit_count(mod);
    exp_bits = rt_integer_bit_count(exp);
    if (rt_integer_zero((s32 *)mod) != 0) {
        libc_assert_fail(rt_integer_diagnostic_source, 0x5D9, rt_modulus_diagnostic);
        libc_memcpy(out, mod, 0x200);
        return;
    }
    if (rt_integer_even((s32 *)mod) != 0) {
        libc_assert_fail(rt_integer_diagnostic_source, 0x5E3, rt_modulus_diagnostic);
        rt_modular_power(out, base, exp, mod);
        return;
    }
    mont_inverse = *(u32 *)mod;
    m0 = mont_inverse;
    mont_inverse += ((mont_inverse + 2) & 4) << 1;
    mont_inverse *= 2 - m0 * mont_inverse;
    mont_inverse *= 2 - m0 * mont_inverse;
    mont_inverse *= 2 - m0 * mont_inverse;
    libc_memcpy(r, base, 0x200);
    rt_integer_shift_left(r, mod_bits);
    mont_inverse = -mont_inverse;
    rt_integer_modulo(r, mod);
    if (exp_bits == 0) {
        rt_integer_init((s32 *)out, 1);
    } else {
        exp_bits--;
        libc_memcpy(t, r, 0x200);
        bit <<= exp_bits & 31;
        i = exp_bits;
        w = i >> 5;
        if (i != 0) {
            u32 *p = (u32 *)(w * 4 + (u32)exp);
            do {
                bit >>= 1;
                if (bit == 0) {
                    bit = 0x80000000;
                    p--;
                }
                rt_integer_montgomery_multiply(t, t, t, mod, mont_inverse);
                if (bit & *p) {
                    rt_integer_montgomery_multiply(t, t, r, mod, mont_inverse);
                }
                if (rt_power_idle_hook) {
                    rt_power_idle_hook();
                }
            } while (--i != 0);
        }
        rt_integer_init((s32 *)r, 1);
        rt_integer_montgomery_multiply(t, t, r, mod, mont_inverse);
        libc_memcpy(out, t, 0x200);
    }
}
