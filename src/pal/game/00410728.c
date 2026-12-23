/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u64 *f8;
    s32 fC;
} Number;

extern void func_00410468(Number *);
extern void func_00410478(Number *);
extern s32 func_0040EAE0(Number *, Number *);
extern s32 func_00411D30(Number *, Number *, s32, Number *, Number *);

s32 func_00410728__pal(Number *value, Number *modulus, s32 arg2)
{
    Number quotient;
    Number remainder;
    s32 result;

    func_00410468(&quotient);
    func_00410468(&remainder);
    while (1) {
        if (func_0040EAE0(value, modulus) >= 0) {
            result = modulus->f8[modulus->f4 - 1] == 0 ? 0x107 : 0x108;
            break;
        }
        result = func_00411D30(value, modulus, arg2, &quotient, &remainder);
        if (result != 0) {
            break;
        }
        if (remainder.f4 != 1) {
            result = 0x10B;
            break;
        }
        if (remainder.f8[0] != 1) {
            result = 0x10B;
        }
        break;
    }
    func_00410478(&quotient);
    func_00410478(&remainder);
    return result;
}
