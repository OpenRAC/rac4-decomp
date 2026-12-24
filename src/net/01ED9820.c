/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; u16 f4; s32 f8; char fC; } Rec_1ED9820;
typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; } Local_1ED9820;
typedef struct {
    u16 f0;
    u16 pad0[3];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    void *f20;
} Obj_1ED9820;

extern s32 (*D_001994D0[])();
extern s32 (*D_001995E8[])();
extern s32 func_01EDA5C0(s32, s32, Rec_1ED9820 *);
extern Local_1ED9820 func_01EDB3E0(s32, s32, s32, s32, s32, s32);

/* Builds a stack message for the object's channel and, on success, returns the new id through out. */
s32 func_01ED9820(Obj_1ED9820 *arg0, s32 arg1, s32 *arg2)
{
    Rec_1ED9820 rec;
    Local_1ED9820 local;
    s32 (*fn)();
    void *buf;
    s32 res;

    local = func_01EDB3E0(0, 0, 4, 0x21, -1, 1 << arg0->fC);
    fn = D_001995E8[7];
    buf = __builtin_alloca(fn(0x10));
    D_001995E8[1](buf, fn(0x10));

    rec.f4 = arg0->f0;
    rec.fC = arg1;
    rec.f8 = arg0->fC;
    rec.f0 = D_001994D0[0](arg0->f20);

    if (rec.f0 == 0)
        return -0x15;
    res = func_01EDA5C0(1, (s32)buf, &rec);
    if (res != 0)
        return res;
    res = D_001995E8[3](buf, &local);
    if (res != 0)
        return res;
    if (arg2 != 0) {
        *arg2 = *(s32 *)((char *)buf + 0x34);
        arg0->f8 = *(s32 *)((char *)buf + 0x34);
    }
    return 0;
}
