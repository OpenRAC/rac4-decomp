#include "common.h"

extern void func_L01_00591C70(void *, s32);
extern void func_0046BDD0(void *);
extern s32 func_00480F40(void *);
extern s32 func_00486E68(void *);
extern s32 func_004E2118(s32, s32, void *, void *, s32);
extern s32 func_L01_00456630(void *);
extern void func_L01_004569E8(void *);
extern void func_L01_00456BC0(void *);
extern s32 func_L01_00456E48(void *, void *, s32);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern u8 *D_003660F8[];

/* Updates the object and selects a target or disables both objects in state four. */
void func_L01_00456498(u8 *a0)
{
    u8 *fAC = *(u8 **)(a0 + 0xAC);
    if (func_L01_00456630(a0))
        return;
    func_L01_004569E8(a0);
    switch (a0[0x20]) {
    case 2: {
        u8 **p;
        u8 *target;
        s32 i;
        u8 *entry;
        func_00480F40(a0);
        target = 0;
        i = 9;
        p = D_003660F8;
        entry = *p;
        do {
            if (entry) {
                s32 result = func_L01_00456E48(entry, a0, 0);
                target = result == 0 ? target : entry;
            }
            p++;
            entry = *p;
        } while (--i >= 0);
        if (a0[0x67] == 0 && target) {
            func_004E2118(2, 0, a0, target + 0xA0, *(s16 *)(a0 + 0xBC));
            func_L01_00591C70(a0, 1);
        } else if (a0[0x67] == 1 && !target) {
            func_L01_00591C70(a0, 0);
        }
        break;
    }
    case 4:
        func_00480F40(a0);
        if (!a0[0x23]) {
            func_0046BDD0(*(void **)(fAC + 0x290));
            func_0046BDD0(a0);
            *(s32 *)(a0 + 0x98) = 0;
            *(u16 *)(*(u8 **)(fAC + 0x290) + 0x34) |= 2;
            *(u16 *)(a0 + 0x34) |= 2;
            return;
        }
        break;
    }
    func_L01_00456BC0(a0);
    func_00486E68(a0);
    func_L01_00593D50(a0, 32.0f, -1.0f, 0.0f);
}