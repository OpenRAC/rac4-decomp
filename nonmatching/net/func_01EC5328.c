/* Not matching yet: BYTES 53/440 (tools/try_func.py func_01EC5328 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad08[0x1C - 0x08];
    s32 unk1C;
    u8 pad20[0x38 - 0x20];
    u8 *unk38;
    s32 unk3C;
    u8 pad40[0x9C - 0x40];
    s32 unk9C;
} NetCtx;

typedef struct {
    u8 pad00[0x48];
    s32 (*unk48)(s32, s32, void *, void *, void *);
    u8 pad4C[0x78 - 0x4C];
    void (*unk78)(void *, void *);
} NetGlobals;

extern void func_0011A370(u8 *, u8 *, s32);
extern void func_0011A518(void *, s32, s32);
extern s32 func_01EA0208(void);
extern s32 func_01EA9550(s32 *arg0, s64 arg1);
extern s32 func_01EA95C0(s32 *arg0);
extern s32 func_01EA9888(u8 *p, u32 v);
extern s32 func_01EC54E0(s32 arg0);
extern s32 func_01EC5618(s32, s32, s32, void *, s32, s32);
extern s32 func_01EC78C8(s32);
extern NetGlobals *D_001681A0;

s32 func_01EC5328(NetCtx *arg0) {
    u8 sp0[0x40];
    u8 sp40[0x40];
    u8 sp80[0x40];
    s32 spC0;
    u8 *s2;
    s32 s4;
    u8 *s5;
    s32 s3;
    s32 s6;
    s32 result;

    result = 2;
    s4 = 0;
    spC0 = 0;
    if ((u32)arg0->unk4 >= 2) {
        return result;
    }
    s5 = arg0->unk38;
    s3 = arg0->unk3C;
    s6 = func_01EC54E0(s3);
    result = func_01EA9550(&spC0, (u64)(u32)s6);
    if (result != 0) {
        return result;
    }
    s2 = (u8 *)spC0;
    func_01EA9888(s2, arg0->unk1C);
    s2 += 4;
    func_01EA9888(s2, func_01EA0208());
    s2 += 4;
    if (func_01EC78C8(arg0->unk0) != 0) {
        if (D_001681A0 != NULL) {
            D_001681A0->unk78(sp0, sp40);
        }
        s4 = D_001681A0->unk48(arg0->unk0 & 0x7FFFFFFF, 0xFFFF, sp0, sp40, sp80) ? 0xCB30 : 0;
        func_0011A370(s2, sp80, 0x40);
    } else {
        func_0011A518(s2, 0, 0x40);
    }
    s2 += 0x40;
    if (s5 != NULL && s3 != 0) {
        func_0011A370(s2, s5, s3);
    }
    if (s4 == 0) {
        s4 = func_01EC5618(arg0->unk9C, (arg0->unk4 == 0) ? 0 : 0x15,
                           0xFFFF, (void *)spC0, s6, 0xC0);
    }
    result = s4;
    if (spC0 != 0) {
        func_01EA95C0(&spC0);
        result = s4;
    }
    return result;
}
