#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 f4;
    u8 f6;
    u8 pad7;
    u8 f8;
    u8 pad9[9];
    u16 f12;
    u32 f14;
} Type1;

extern s32 func_0048A8B0(s32, Type1 **);
extern void func_0048A9F8(void *, void *);
extern u32 func_0048A9A8(s32, Type1 *);

/* Allocates and initializes a record before registering it. */
u32 func_0048A170(s32 a0, s32 a1, s32 a2, u32 a3, s32 a4)
{
    u32 result = 0xFFFFFFFF;
    Type1 *p = NULL;

    if (func_0048A8B0(a0, &p) != 0) {
        func_0048A9F8((void *)a0, p);
        p->f12 = a4;
        p->f6 = a2;
        p->f4 = a1;
        p->f14 = a3;
        p->f8 = 1;
        result = func_0048A9A8(a0, p);
    }
    return result;
}
