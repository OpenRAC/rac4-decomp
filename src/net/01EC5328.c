/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0x14];
    u32 f1C;
    u8 pad20[0x18];
    u8 *f38;
    s32 f3C;
    u8 pad40[0x5C];
    void *f9C;
} Req;

typedef struct {
    u8 pad0[0x48];
    s32 (*f48)(s32, s32, u8 *, u8 *, u8 *);
    u8 pad4C[0x2C];
    void (*f78)(u8 *, u8 *);
} Ops;

extern Ops *D_001681A0[];
extern void func_0011A370(u8 *, u8 *, s32);
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA0208(void);
extern s32 func_01EA9550(s32 *arg0, s64 arg1);
extern s32 func_01EA95C0(s32 *arg0);
extern s32 func_01EA9888(u8 *p, u32 v);
extern s32 func_01EC54E0(s32 arg0);
extern s32 func_01EC5618(void *ctx, s32 type, s32 arg2, u8 *src, u32 len, s32 flags);
extern s32 func_01EC78C8(s32 session);

s32 func_01EC5328(Req *req) {
    s32 ret;
    s32 err = 0;
    u8 *handle = 0;
    u8 *extra = req->f38;
    s32 len = req->f3C;
    u8 a[0x40];
    u8 b[0x40];
    u8 c[0x40];
    u8 *p;
    u32 size;

    if (req->f4 >= 2) {
        return 2;
    }
    {
        size = func_01EC54E0(len);
        ret = func_01EA9550((s32 *)&handle, size);
        if (ret != 0) {
            return ret;
        }
        {
            p = handle;
            func_01EA9888(p, req->f1C);
            p += 4;
            func_01EA9888(p, func_01EA0208());
            p += 4;
            if (func_01EC78C8(req->f0) != 0) {
                if (D_001681A0[0] != 0) {
                    D_001681A0[0]->f78(a, b);
                }
                err = D_001681A0[0]->f48(req->f0 & 0x7FFFFFFF, 0xFFFF, a, b, c) ? 0xCB30 : 0;
                func_0011A370(p, c, 0x40);
            } else {
                func_0011A518(p, 0, 0x40);
            }
            p += 0x40;
            if (extra != 0 && len != 0) {
                func_0011A370(p, extra, len);
            }
            if (err == 0) {
                err = func_01EC5618(req->f9C, req->f4 ? 0x15 : 0, 0xFFFF, handle, size, 0xC0);
            }
            if (handle != 0) {
                func_01EA95C0((s32 *)&handle);
            }
            return err;
        }
    }
}
