#include "common.h"

extern s32 D_00222B98;

extern void func_0046C6B0(void *);
extern s32 func_00453D80(void *);
extern s32 func_00472E70(s32, s32);
extern void func_00449A28(void *, void (*)(), s32);
extern void func_L01_00442B18();

void func_L01_00442518(u8 *arg0) {
    u8 *v;
    u8 *t;

    v = *(u8 **)(arg0 + 0xAC);
    *(u16 *)(arg0 + 0x6A) += 1;
    if (arg0 == NULL || arg0[0x20] == 0xFE || arg0[0x20] == 0xFD
        || (t = *(u8 **)(arg0 + 0xB8)) == NULL || t[0x20] == 0xFE || t[0x20] == 0xFD
        || *(u16 *)(arg0 + 0x6A) >= *(s16 *)(v + 0xC)) {
        func_0046C6B0(arg0);
        return;
    }
    if (func_00453D80(v + 0xF) != 0) {
        v[0xE] ^= 1;
        v[0xF] = func_00472E70(2, 3);
    }
    func_00449A28(&D_00222B98, func_L01_00442B18, (s32)arg0);
}
