/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BD280). */
/* ee29 near miss (needs @ee29 without -fopt-stack): only diff is $s0/$s1 swap (retail h in $s0, s in $s1; move s1,a0 before move s0,zero); tried h=0 after check, local copy of s (gives h in s0 but s copied late), for/while forms, char types */
extern long func_0012FE48(long, long);

unsigned long func_L00_004F9080(s8 *s)
{
    unsigned long h = 0;
    long k;
    unsigned long v;
    s32 r;

    if (s == 0 || *s == 0) {
        return 0;
    }
    k = 0x100;
    do {
        v = k | *s++;
        r = (s32)((v >> 2) ^ v) & 0xF;
        k += 0x100;
        h = (h << r) | (h >> (32 - r));
        h = h & 0xFFFFFFFF;
        h = h ^ func_0012FE48(v, v);
    } while (*s != 0);
    return (h >> 16) ^ h;
}
