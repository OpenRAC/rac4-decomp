/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004FC5C0). */
typedef struct {
    unsigned long *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type2;

extern void *func_L00_005382C8(void *, s32);
extern void *func_0011A370(void *, const void *, unsigned int);

s32 func_L00_005383D0(s32 arg0, s32 arg1) {
    Type2 *a = (Type2 *)arg0;
    Type2 *b = (Type2 *)arg1;
    if (a == b) {
        return (s32)a;
    }
    if (b->f4 > a->f8) {
        if (func_L00_005382C8(a, b->f4) == 0) {
            return 0;
        }
    } else if (a == 0) {
        return 0;
    }
    func_0011A370(a->f0, b->f0, b->f4 * 8);
    if ((a->f4 = b->f4) == 0) {
        if (a->f0 != 0) {
            *a->f0 = 0;
        }
    }
    a->fC = b->fC;
    return (s32)a;
}
