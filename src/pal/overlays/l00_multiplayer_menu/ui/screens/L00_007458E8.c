#include "common.h"
#include "names/pal/core.h"

typedef struct Type1 Type1;

typedef struct {
    u8 pad0[0x28];
    void (*f28)(Type1 *, s8 *);
} Type2;

struct Type1 {
    u8 pad0[0x58];
    Type2 *f58;
};

typedef struct {
    u8 pad0[0xB0];
    Type1 *fB0[54];
    u8 pad188[0x26C - 0x188];
    s32 f26C;
    u8 pad270[0x358 - 0x270];
    s32 f358;
} Type3;

extern void *libc_memset(void *, s32, u32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern const char *func_0045E850(s32 id);
extern s32 func_L00_0073FBE8(s16 ch);

extern s16 D_004EBB18[][5];
extern s8 D_00221290[];
extern s8 D_00221298[];
extern s8 D_002212A0[];
extern s8 D_002212A8[];
extern s8 D_002212B0__pal[];
extern s8 D_002212B8__pal[];

/* Sets the 47 key labels from table column a->f26C, then six formatted text labels on widgets 47..52. */
void func_L00_007458E8(Type3 *a)
{
    s8 buf[0x20];
    s32 i;
    s32 c;
    s8 *fmt;

    libc_memset(buf, 0, 0x20);
    for (i = 0; i < 47; i++) {
        c = func_L00_0073FBE8(D_004EBB18[i][a->f26C]);
        if (c & 0x8000) {
            buf[0] = c >> 8;
            buf[1] = c;
            buf[2] = 0;
        } else {
            buf[0] = c;
            buf[1] = 0;
        }
        a->fB0[i]->f58->f28(a->fB0[i], buf);
    }
    libc_sprintf(buf, D_00221290, func_0045E850(0x11C4));
    a->fB0[47]->f58->f28(a->fB0[47], buf);
    libc_sprintf(buf, D_00221298, func_0045E850(0x11C3));
    a->fB0[48]->f58->f28(a->fB0[48], buf);
    libc_sprintf(buf, D_002212A0, func_0045E850(0x23D7));
    a->fB0[49]->f58->f28(a->fB0[49], buf);
    libc_sprintf(buf, D_002212A8, func_0045E850(0x11C2));
    a->fB0[50]->f58->f28(a->fB0[50], buf);
    if (a->f358 & 1) {
        fmt = D_002212A0;
    } else {
        fmt = D_002212B0__pal;
    }
    libc_sprintf(buf, fmt, func_0045E850(0x1397));
    a->fB0[51]->f58->f28(a->fB0[51], buf);
    libc_sprintf(buf, D_002212B8__pal, func_0045E850(0x1396));
    a->fB0[52]->f58->f28(a->fB0[52], buf);
}
