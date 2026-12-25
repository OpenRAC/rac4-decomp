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

/* Builds a class 4, type 0x20 message describing the slot and sends it to the peer of the slot's
   index; writes the message's sequence id to the slot and to out_id. Returns 0 or an error. */
s32 func_01ED94F0(Obj *slot, s32 *out_id)
{
    Rec rec;
    Type1 local;
    s32 (*fn)();
    void *message;
    s32 error;
    s32 nib;

    local = func_01EDB3E0(0, 0, 4, 0x20, -1, 1 << slot->fC);
    fn = D_001995E8[7];
    message = __builtin_alloca(fn(0x14));
    D_001995E8[1](message, fn(0x14));

    rec.f10 = slot->f0;
    nib = slot->f24;
    rec.f12 = nib & 0xF;
    rec.fC = slot->f14;
    rec.f0 = D_001994D0[0](slot->f20);
    rec.f8 = slot->f10;
    rec.f4 = slot->fC;

    if (rec.f0 == 0)
        return -0x15;
    error = func_01EDA4F8(1, (s32)message, &rec);
    if (error != 0)
        return error;
    error = D_001995E8[3](message, &local);
    if (error != 0)
        return error;
    if (out_id != 0) {
        *out_id = *(s32 *)((char *)message + 0x34);
        slot->f8 = *(s32 *)((char *)message + 0x34);
    }
    return 0;
}
