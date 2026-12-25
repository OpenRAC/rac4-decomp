/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void rt_integer_init(s32 *p, s32 x);
extern void rt_integer_set_bit(s32 arg0, u32 arg1);
extern u32 func_01EAD5D8(void *);
extern s32 func_01EAD6AC(void *, void *);
extern void func_01EAD714(void *, s32);
extern void func_01EAD840(void *, s32);
extern void func_01EADA00(void *, void *);

/* Divides the 512-byte integer arg0 by arg1 with shift and subtract: the remainder is left in
   remainder and the quotient bits are set in quotient. */
void func_01EAD020(u8 *value, u8 *modulus, s32 *quotient, u8 *remainder) {
    u8 shifted_modulus[0x200];
    u32 var_s0;
    u32 var_s1;
    u32 temp_s2;
    s32 var_s4;
    u32 temp;

    libc_memcpy(shifted_modulus, modulus, 0x200);
    libc_memcpy(remainder, value, 0x200);
    var_s1 = func_01EAD5D8(remainder);
    var_s0 = func_01EAD5D8(shifted_modulus);
    rt_integer_init(quotient, 0);
    temp_s2 = var_s0;
    if (var_s0 < var_s1) {
        temp = var_s1 - var_s0;
        var_s0 = var_s1;
        func_01EAD840(shifted_modulus, temp);
    }
    var_s4 = var_s1 < temp_s2;
    while (1) {
        if (var_s4 != 0) {
            return;
        }
        if (var_s1 < var_s0) {
            temp = var_s0 - var_s1;
            var_s0 = var_s1;
            func_01EAD714(shifted_modulus, temp);
        }
        if (func_01EAD6AC(remainder, shifted_modulus) != 0) {
            func_01EADA00(remainder, shifted_modulus);
            var_s1 = func_01EAD5D8(remainder);
            rt_integer_set_bit(quotient, var_s0 - temp_s2);
            var_s4 = var_s1 < temp_s2;
            continue;
        }
        if (temp_s2 >= var_s0) {
            return;
        }
        var_s0 -= 1;
        func_01EAD714(shifted_modulus, 1);
    }
}
