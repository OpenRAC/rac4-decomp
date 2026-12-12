/* Not matching yet: BYTES 8/400 (tools/try_func.py func_L01_006ACC90 --diff). Not part of the build. */
#include "vu0.h"

extern void *func_00595D70(void *);
extern void func_L00_005F4648(void *arg0, s32 arg1);
extern void func_L00_007037C0(void *, void *, s32);
extern s32 func_L01_006ACBE8(s32 arg0);
extern void func_L01_006ACC28(void *arg0);
extern void *func_L01_006B3AB0(void *arg0);

s32 D_00220844 = 0;
extern s32 D_0021E824;
extern s32 D_172160[];
extern u8 D_37B320[];
extern u8 *D_37F428[];

// Create the next object of this kind for arg1, link the two and fill its state from arg1 and its info.
void *func_L01_006ACC90(s32 arg0, u8 *arg1) {
    s32 idx;
    u8 *info;
    u8 *obj;
    u8 *p;

    idx = func_L01_006ACBE8(arg0);
    info = D_37F428[idx];
    obj = func_L01_006B3AB0(D_37B320 + D_00220844 * 0x340);
    *(u8 **)(arg1 + 0x90) = obj;
    *(u8 **)(obj + 0x324) = info;
    *(s32 *)obj = (D_00220844 + 1) | 0x2000000;
    *(s16 *)(obj + 0x2DC) = idx;
    *(u8 **)(obj + 0x2B0) = arg1;
    *(u16 *)(obj + 0x2E4) = *(u16 *)(arg1 + 0xB2);
    if (D_0021E824 == 1) {
        func_L00_005F4648(arg1, 10);
        *(s32 *)(obj + 0x2D4) = *(s32 *)(info + 0x10);
    } else {
        func_L00_005F4648(arg1, 0);
        *(s32 *)(obj + 0x2D4) = 0x3C;
        *(s32 *)(*(u8 **)(arg1 + 0xAC) + 0x10) = 0;
    }
    *(s32 *)(obj + 0x2D8) = *(s32 *)(info + 0xC);
    *(vu0_q *)(obj + 0x270) = *(vu0_q *)(arg1 + 0x10);
    *(vu0_q *)(obj + 0x280) = *(vu0_q *)(arg1 + 0xF0);
    *(u8 **)(obj + 0x110) = info + 0x60;
    *(vu0_q *)(obj + 0x210) = *(vu0_q *)(arg1 + 0x10);
    *(vu0_q *)(obj + 0x220) = *(vu0_q *)(arg1 + 0xF0);
    *(vu0_q *)(obj + 0x1F0) = *(vu0_q *)(arg1 + 0x10);
    *(vu0_q *)(obj + 0x200) = *(vu0_q *)(arg1 + 0xF0);
    qzero(obj + 0x290);
    qzero(obj + 0x2A0);
    *(s32 *)(obj + 0x2F4) = 0;
    *(s32 *)(obj + 0x2C0) = D_172160[0x86];
    func_L00_007037C0(obj + 0x20, arg1 + 0x10, D_172160[0x86]);
    *(s32 *)(obj + 0x330) = 0;
    *(s32 *)(obj + 0x334) = 0;
    D_00220844++;
    func_L01_006ACC28(info);
    p = func_00595D70(arg1);
    if (p != 0) {
        *(s32 *)(p + 0x48) = 6;
        p[0x11] = 0;
        *(s32 *)(p + 0x30) = 0;
        *(s32 *)(p + 0) = 0;
    }
    return obj;
}
