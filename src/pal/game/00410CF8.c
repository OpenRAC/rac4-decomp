/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 capacity, count;
    u64 *limbs;
} Big;

extern u64 func_0012FE48(u64, u64);
extern s32 func_004105C0__pal(s32, Big *);
extern void func_00403308(void *, s32, u32);
extern void func_00412DD8__pal(u64, Big *, s32, s32, Big *, s32);
extern s32 func_00412BB0(s32, Big *);
extern s32 func_00412D00(s32, Big *);
extern s32 func_0040EAE0(Big *, Big *);
extern s32 func_00412620(Big *, Big *);

/* Multiply two limb arrays with a reduction step for each word of the modulus. */
s32 func_00410CF8__pal(Big *a, Big *b, Big *modulus, u64 factor, Big *result)
{
    s32 n = modulus->count;
    s32 twice = 2 * n;
    s32 count, i, error;
    u64 *out, *input;

    if (result->capacity < twice + 3) {
        error = func_004105C0__pal(twice + 3, result);
        if (error)
            return error;
    }
    out = result->limbs;
    func_00403308(out, 0, n * 16 + 24);
    result->count = 1;
    count = a->count;
    input = a->limbs;
    for (i = 0; i < count; ++i) {
        func_00412DD8__pal(input[i], b, 0, b->count, result, i);
        func_00412DD8__pal(func_0012FE48(out[i], factor), modulus, 0, n, result, i);
    }
    for (; i < n; ++i)
        func_00412DD8__pal(func_0012FE48(out[i], factor), modulus, 0, n, result, i);
    result->count = twice + 1;
    func_00412BB0(n, result);
    func_00412D00(n, result);
    if (func_0040EAE0(result, modulus) >= 0) {
        error = func_00412620(modulus, result);
        if (error)
            return error;
    }
    return 0;
}
