/* cflags: @ee296 -O2 -G0 -fno-strength-reduce */
#include "common.h"

extern char D_00199DF8[];
extern char D_00199E40[];
extern void func_0011EAA0(char *file, s32 line, char *expr);
extern void *func_01EAEA48(void *,const void *,s32);
extern void *func_01EB1C60(void *,const void *,s32);
extern s32 func_01EE2FE0(void *arg0);
extern s32 func_01EE2FE8(u8 *arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 w[12];
} Type1;

/* Builds the packet at arg1 from the state at arg0 and returns its length, or 0 when there is no link yet. */
s32 func_01EDEEB8(u8 *arg0, u8 *arg1)
{
    u32 n;
    s32 i;
    u32 r;
    u32 v;
    u32 len;
    u8 *p;
    u8 *q;
    u8 *d9;
    u8 *d;
    void *link;
    s32 ret;

    link = *(void **)(arg0 + 0x34);
    if (link == 0) {
        func_0011EAA0(D_00199DF8, 0x148, D_00199E40);
        link = *(void **)(arg0 + 0x34);
        if (link == 0) {
            goto fail;
        }
    }
    i = 0x30;
    n = func_01EE2FE0(link);
    if (n == 0) {
fail:
        return 0;
    }
    p = arg0 + 0xE0;
    do {
        p -= 1;
        i -= 4;
        r = ((u32 (*)(void)) *(s32 *)(arg0 + 0x48))();
        *p = (u8)r;
        v = r >> 8;
        p -= 1;
        *p = (u8)v;
        v = r >> 16;
        p -= 1;
        *p = (u8)v;
        v = r >> 24;
        p -= 1;
        *p = (u8)v;
    } while (i != 0);
    len = n + 4;
    arg0[0xB0] = 3;
    arg0[0xB1] = 0;
    arg1[0] = 0x16;
    arg1[1] = 3;
    arg1[3] = (u8)(len >> 8);
    arg1[2] = 0;
    arg1[4] = (u8)len;
    q = arg1 + 5;
    q[0] = 0x10;
    arg1[6] = (u8)(n >> 16);
    arg1[7] = (u8)(n >> 8);
    arg1[8] = (u8)n;
    i = n - 0x30;
    d9 = arg1 + 9;
    if (i != 0) {
        do {
            do {
                v = ((u32 (*)(void)) *(s32 *)(arg0 + 0x48))();
                v &= 0xFF;
            } while (v == 0);
            i -= 1;
            d9[i] = (u8)v;
        } while (i != 0);
    }
    p = d9 + n;
    d9[1] = 2;
    d9[0] = 0;
    d = p - 0x30;
    ret = p - arg1;
    d[-1] = 0;
    *(Type1 *)d = *(Type1 *)(arg0 + 0xB0);
    func_01EE2FE8(*(u8 **)(arg0 + 0x34), (s32)d9, n);
    func_01EB1C60(arg0 + 0x1B0, q, len);
    func_01EAEA48(arg0 + 0x150, q, len);
    return ret;
}
