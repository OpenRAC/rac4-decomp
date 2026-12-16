/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D7B38 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct S_004D7B38 {
    u8 pad0[0x1069C];
    u8 *src;       /* 1069C */
    s32 len1;      /* 106A0 */
    u8 *buf2;      /* 106A4 */
    s32 len2;      /* 106A8 */
    u8 *dst;       /* 106AC */
    s32 off;       /* 106B0 */
    u8 pad1[0x106D0 - 0x106B4];
    s32 sema;      /* 106D0 */
    u8 pad2[0x1070C - 0x106D4];
    s32 arg;       /* 1070C */
    u8 pad3[4];
    s32 (*fn1)(void);   /* 10714 */
    s32 (*fn2)(u8 *, s32, s32);   /* 10718 */
    u8 pad4[4];
    s32 (*fn3)(void);   /* 10720 */
} S_004D7B38;

extern S_004D7B38 D_004885B0;
s32 func_L00_00513570(s32 op, s32 arg1, s32 arg2);
extern s32 func_L00_00511940(void);
extern s32 func_L00_0050CA78(void);
extern void func_00126BC0(s32);
extern s32 func_00126BF0(s32);

s32 func_L00_00513938(s32 op, s32 arg1, s32 arg2) {
    s32 ret;
    s32 k;
    u8 *s;
    u8 *d;
    u8 *s2;
    u8 *d2;

    ret = func_L00_00513570(op, arg1, arg2);
    if (ret < 0) {
        return ret;
    }
    if (func_L00_00511940() > 0) {
        return -0x259;
    }
    func_00126BC0(D_004885B0.sema);
    ret = D_004885B0.fn1();
    func_00126BF0(D_004885B0.sema);
    if (ret >= 0) {
        d = D_004885B0.dst;
        s = D_004885B0.src;
        for (k = 0; k < D_004885B0.len1; k++) {
            d[k] = s[k];
        }
        D_004885B0.off = D_004885B0.len1;
        d2 = D_004885B0.dst + D_004885B0.off;
        s2 = D_004885B0.buf2;
        for (k = 0; k < D_004885B0.len2; k++) {
            d2[k] = s2[k];
        }
        D_004885B0.off = D_004885B0.off + D_004885B0.len2;
        {
            u8 *q = D_004885B0.src;
            s32 n;
            for (n = 0; n < 0x400; n++) {
                q[n] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
            }
        }
        {
            u8 *q = D_004885B0.buf2;
            u32 n;
            for (n = 0; n < 0x8033; n++) {
                q[n] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
            }
        }
        func_00126BC0(D_004885B0.sema);
        ret = D_004885B0.fn2(D_004885B0.dst, D_004885B0.off, D_004885B0.arg);
        func_00126BF0(D_004885B0.sema);
        if (ret >= 0) {
            if (ret != D_004885B0.off) {
                ret = -0x6B;
            } else {
                {
                    u8 *q = D_004885B0.dst;
                    u32 n;
                    for (n = 0; n < 0x8433; n++) {
                        q[n] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
                    }
                }
                return ret;
            }
        }
    }
    {
        u8 *q = D_004885B0.src;
        s32 n;
        for (n = 0; n < 0x400; n++) {
            q[n] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = D_004885B0.buf2;
        u32 n;
        for (n = 0; n < 0x8033; n++) {
            q[n] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = D_004885B0.dst;
        u32 n;
        for (n = 0; n < 0x8433; n++) {
            q[n] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
        }
    }
    func_00126BC0(D_004885B0.sema);
    D_004885B0.fn3();
    func_00126BF0(D_004885B0.sema);
    return ret;
}
