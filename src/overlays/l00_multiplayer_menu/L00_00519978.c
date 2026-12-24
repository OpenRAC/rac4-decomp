/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    void *f10;
} Arg519978;

typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
    s32 padC[5];
} Desc519978;

extern s32 func_L00_00537F68(void *);
extern s32 func_L00_00535150(Desc519978 *, s32);
extern s32 func_L00_00535FB0(s32, s32, s32);

s32 func_L00_00519978(Arg519978 *arg0) {
    Desc519978 desc;
    u8 buf[16];
    s32 bits;
    s32 res;

    bits = func_L00_00537F68(arg0->f10);
    desc.f0 = (bits + 7) / 8;
    desc.f8 = buf;
    desc.f4 = 2;
    buf[0] = 0xFF;
    res = func_L00_00535150(&desc, 0);
    return func_L00_00535FB0(1, res * 2, 16);
}
