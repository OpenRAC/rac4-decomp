#include "common.h"

extern void func_L00_006F5760(void *);
extern void func_00473A88(void *, s32, s32);

void *D_00221B88 = 0;

void func_L15_004A0D80(u8 *arg0) {
    u8 *v = *(u8 **)(arg0 + 0xAC);

    D_00221B88 = arg0;
    arg0[0x31] = 0;
    *(u16 *)(arg0 + 0x34) |= 1;
    *(s32 *)(v + 0x70) = (s32)(*(s16 *)(v + 0x74) * 60.0f);
    func_L00_006F5760(arg0);
    func_00473A88(arg0, 1, -1);
}
