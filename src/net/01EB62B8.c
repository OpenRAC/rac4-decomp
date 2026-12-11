/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void *func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EB6788(void *arg0, u32 arg1);

typedef struct Type1 {
    u32 f0;
    struct Type1 *f4;
} Type1;

typedef struct {
    u32 f0;
    u32 f4;
    void *f8;
    Type1 *fC;
} Type2;

typedef struct {
    u8 *f0;
    s32 f4;
} Type3;

typedef struct {
    Type3 f0[8];
    u32 f40;
    s32 f44;
} Type4;

// Allocate a buffer node, copy scattered chunks into it, and link into list.
s32 func_01EB62B8(Type2 *arg0, Type1 *arg1, Type4 *arg2) {
    u32 size;
    Type1 *node;
    u8 *dst;
    s32 i;

    if (arg0 == NULL || arg0->f8 == NULL || arg0->f0 == 0) {
        return 2;
    }
    if (arg2 == NULL) {
        return 2;
    }
    if (arg2->f40 == 0) {
        return 2;
    }
    size = arg2->f40 + 8;
    if ((arg0->f0 - arg0->f4) < size) {
        return 0x12D;
    }
    dst = (u8 *)func_01EB6788(arg0->f8, size);
    if (dst == NULL) {
        return 0x12D;
    }
    node = (Type1 *)dst;
    node->f0 = arg2->f40;
    dst += 8;
    for (i = arg2->f44 - 1; i >= 0; i--) {
        if (arg2->f0[i].f0 != NULL && arg2->f0[i].f4 != 0) {
            func_0011A370(dst, arg2->f0[i].f0, arg2->f0[i].f4);
            dst += arg2->f0[i].f4;
        }
    }
    if (arg1 == NULL) {
        node->f4 = arg0->fC;
        arg0->fC = node;
    } else {
        node->f4 = arg1->f4;
        arg1->f4 = node;
    }
    arg0->f4 += size;
    return 0;
}
