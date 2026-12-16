/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004B3950 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct {
    u8 pad0[0x10688];
    unsigned long flags;
    u8 pad1[0x4];
    s32 unk10694;
    u8 pad2[0x20];
    s32 unk106B8;
    u8 pad3[0xC];
    s32 unk106C8;
    u8 pad4[0x14];
    s32 unk106E0;
    u8 pad5[0x1C];
    s32 unk10700[3];
} S_004B3950;

extern s32 D_004885AC;
extern S_004B3950 D_004885B0;
extern s32 func_L00_00509A00(void);
extern s32 func_L00_00509BD8(void);
extern s32 func_L00_005116E0(void);
extern void func_L00_00511700(void);
extern void func_L00_00511728(void);
extern s32 func_00126BE0(s32);
extern void func_00126BC0(s32);

s32 func_L00_004EF750(s32 arg) {
    S_004B3950 *p = &D_004885B0;
    s32 *q = p->unk10700;
    s32 r;

    if (arg == 0) {
        return -11;
    }
    if (D_004885AC == 0) {
        return -8;
    }
    r = func_L00_00509A00();
    if (r > 0) {
        r = func_L00_00509BD8();
        if (r < 0) {
            return r;
        }
        if (r == 0) {
            return -0x194;
        }
    } else if (r < 0) {
        return r;
    }
    if (func_L00_005116E0() == 0) {
        return -3;
    }
    p->unk10694 = arg;
    p->flags = (((p->flags & ~0x3800) | 0x800) & ~0x700);
    r = func_L00_00509A00();
    if (r > 0) {
        if (!(D_004885B0.unk106B8 & 1)) {
            p->flags = (p->flags & ~0xC000) | 0x8000;
        } else {
            p->flags = p->flags & ~0xC000;
        }
    } else if (r != 0) {
        return r;
    } else {
        p->flags = p->flags & ~0xC000;
    }
    p->unk106E0 = 1;
    func_00126BE0(D_004885B0.unk106C8);
    q[0] = 9;
    q[2] = 1;
    func_00126BC0(D_004885B0.unk106C8);
    func_L00_00511700();
    func_L00_00511728();
    return 0;
}
