/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_00126BC0(s32);
extern void func_00126BE0(s32);

typedef struct {
    s32 f0[8];
} Type3;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[8];
    s32 f1C;
    u8 pad20[0xC0];
    Type3 fE0;
    u8 pad100[0x10];
} Type1;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    s32 f40;
    u8 pad44[0x44];
    Type1 f88[1];
} Type2;

extern Type2 D_1BCC28;

s32 func_00154DE0__pal(s32 arg0, Type3 *arg1) {
    s32 idx = arg0 - 1;
    Type1 *e;
    s32 ret;

    if (D_1BCC28.f40 < idx || idx < 0 || arg1 == NULL) {
        return 0x80000004;
    }
    e = &D_1BCC28.f88[idx];
    switch (e->f1C) {
    case 4:
        ret = 1;
        break;
    case 1:
    case 2:
        ret = 0x8000000F;
        break;
    case 6:
        ret = 0x80000006;
        break;
    default:
        ret = 0x80000000;
        break;
    }
    if (ret != 1) {
        return ret;
    }
    if (e->f10 != 0) {
        return e->f10;
    }
    func_00126BE0(D_1BCC28.f2C);
    *arg1 = e->fE0;
    func_00126BC0(D_1BCC28.f2C);
    return 0;
}
