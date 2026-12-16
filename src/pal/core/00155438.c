/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
} Type1;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[3];
    u16 f8;
    u16 fA;
    u16 fC;
} Type2;

extern u32 func_001550F8(u32 key, Type1 flags, void *table, s32 count);

/* Packs four flag bits from arg0, then returns its key byte or the func_001550F8 lookup, with high flag bits set. */
u32 func_00155438__pal(Type2 *arg0, void *arg1, s32 arg2) {
    Type1 flags;
    u32 high;
    u32 key;
    u32 ret;

    flags.f0 = (arg0->fA & 0x22) != 0;
    flags.f1 = (arg0->f8 >> 1) & 1;
    flags.f3 = (arg0->fA >> 6) & 1;
    flags.f2 = arg0->f8 & 1;
    key = arg0->f4;
    high = 0;
    if (arg0->fC == 3) {
        high = 0x20000000;
    }
    if (arg0->fA & 4) {
        return key | high | 0x80000000;
    }
    ret = func_001550F8(key, flags, arg1, arg2);
    if (ret == 0) {
        ret = key;
        high |= 0x80000000;
    }
    return ret | high;
}
