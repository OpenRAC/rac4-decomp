/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; u16 f10; char f12; } Rec;
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; } Type1;
typedef struct {
    u16 f0;
    u16 pad0[3];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Obj;

extern s32 (*D_001994D0[])();
extern s32 (*D_001995E8[])();
extern s32 func_01EDA4F8(s32, s32, Rec *);
extern Type1 func_01EDB3E0(s32, s32, s32, s32, s32, s32);

s32 func_01ED94F0(Obj *arg0, s32 *arg1)
{
    Rec rec;
    Type1 local;
    s32 (*fn)();
    void *buf;
    s32 res;
    s32 nib;

    local = func_01EDB3E0(0, 0, 4, 0x20, -1, 1 << arg0->fC);
    fn = D_001995E8[7];
    buf = __builtin_alloca(fn(0x14));
    D_001995E8[1](buf, fn(0x14));

    rec.f10 = arg0->f0;
    nib = arg0->f24;
    rec.f12 = nib & 0xF;
    rec.fC = arg0->f14;
    rec.f0 = D_001994D0[0](arg0->f20);
    rec.f8 = arg0->f10;
    rec.f4 = arg0->fC;

    if (rec.f0 == 0)
        return -0x15;
    res = func_01EDA4F8(1, (s32)buf, &rec);
    if (res != 0)
        return res;
    res = D_001995E8[3](buf, &local);
    if (res != 0)
        return res;
    if (arg1 != 0) {
        *arg1 = *(s32 *)((char *)buf + 0x34);
        arg0->f8 = *(s32 *)((char *)buf + 0x34);
    }
    return 0;
}
