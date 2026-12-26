/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern void rt_montgomery_power(void *, void *, void *, void *);

/* Reverses the byte order of the modulus mod and the data `data`, raises the data to the power
   exponent and writes the result back to data in the original byte order. */
void rt_modular_power_reversed(u8 *mod, u32 mod_len, s32 exponent, u8 *data, u32 data_len) {
    s32 exp_number[0x80];
    u8 mod_number[0x200];
    u8 data_number[0x200];
    u8 result[0x200];
    u8 *p;
    u8 *q;
    u32 i;
    u8 *s;

    libc_memset(exp_number, 0, 0x200);
    libc_memset(mod_number, 0, 0x200);
    libc_memset(data_number, 0, 0x200);
    libc_memset(result, 0, 0x200);
    exp_number[0] = exponent;
    s = mod;
    p = mod_number + mod_len;
    for (i = 0; i < mod_len; i++) {
        *--p = *s++;
    }
    q = data;
    p = data_number + data_len;
    for (i = 0; i < data_len; i++) {
        *--p = *q++;
    }
    rt_montgomery_power(result, data_number, exp_number, mod_number);
    q = data;
    p = result + data_len;
    for (i = 0; i < data_len; i++) {
        *q++ = *--p;
    }
}
