/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_00508758. */
#include "common.h"

extern s32 func_003FE8B0(void *, s32 **, s32);
extern void func_00403308(void *, s32, s32);

typedef struct {
    u8 b[8];
} S8;

typedef struct {
    s32 pad0[3];
    void *unkC;
    u8 *unk10;
    S8 unk14;
    s32 unk1C;
    s32 unk20;
} Obj;

typedef struct {
    void *vtbl;
    s32 pad4[3];
    Obj *obj;
    s32 unk14;
} Buf;

extern void *func_004033B0(s32);
extern void func_003FE7D0(void *);
extern void func_00403440(void *);
extern u8 D_003CD188[];

s32 func_00408740__pal(void **arg0, s32 count, s32 arg2, s32 arg3, S8 *arg4) {
    s32 size;
    Obj *obj;
    Buf *buf;
    u8 *p;

    obj = func_004033B0(0x24);
    if (obj == 0) {
        return 0x206;
    }
    func_00403308(obj, 0, 0x24);
    func_003FE7D0(obj);
    size = count * 4;
    p = func_004033B0(size + 0x20);
    if (p == 0) {
        func_00403440(obj);
        return 0x206;
    }
    func_00403308(p, 0, size + 0x20);
    buf = (Buf *)p;
    p += 0x18;
    buf->vtbl = D_003CD188;
    buf->obj = obj;
    buf->unk14 = 0;
    obj->unk20 = arg3;
    obj->unk1C = arg2;
    p = p - ((u32)p & 7) + 8;
    obj->unk10 = p;
    if (arg4 != 0) {
        obj->unk14 = *arg4;
    }
    if (func_003FE8B0(obj, (s32 **)arg0, size) != 0) {
        func_00403440(buf->obj);
        func_00403440(buf);
        return 0x206;
    }
    func_00403308(*arg0, 0xFF, size);
    obj->unkC = *arg0;
    ((void **)((u8 *)*arg0 + size))[-2] = buf;
    ((void **)((u8 *)*arg0 + size))[-1] = 0;
    return 0;
}
