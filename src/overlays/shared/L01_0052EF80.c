#include "common.h"

extern void func_L00_00596A28(s32, s32, s32, s32);
extern void func_L00_005B0038(void *, void (*)(void), void *);
extern void func_L01_0052CB48(s32, s32);
extern void func_L01_0052EBD0(void);
extern s32 D_00222A9C;
extern u8 D_0023F600[];

void func_L01_0052EF80(void) {
    u8 *obj;
    s32 s1;
    s32 s2;

    func_L00_00596A28(3, 0x96, 0, 0);
    func_L00_00596A28(4, 0x96, 0, 0);
    obj = D_0023F600;
    s1 = *(s32 *)(obj + 0x218);
    s2 = *(s32 *)(obj + 0x20C);
    if ((u32)(*(s32 *)(obj + 0x74) - 0xCF4) < 0x58U) {
        func_L01_0052CB48(s1, 0);
        func_L00_005B0038(&D_00222A9C, func_L01_0052EBD0, s2);
    }
    if ((u32)(*(s32 *)(obj + 0x74) - 0xD49) < 0x5FU) {
        func_L00_005B0038(&D_00222A9C, func_L01_0052EBD0, s2);
        func_L01_0052CB48(s1, 1);
    }
    if ((u32)(*(s32 *)(obj + 0x74) - 0xDA8) < 0x4BU) {
        func_L01_0052CB48(s1, 2);
        func_L00_005B0038(&D_00222A9C, func_L01_0052EBD0, s2);
    }
    if ((u32)(*(s32 *)(obj + 0x74) - 0xDF3) < 0x44U) {
        func_L01_0052CB48(s1, 3);
        func_L00_005B0038(&D_00222A9C, func_L01_0052EBD0, s2);
    }
    if ((u32)(*(s32 *)(obj + 0x74) - 0xE62) < 0x1FU) {
        func_L01_0052CB48(s1, 5);
        func_L00_005B0038(&D_00222A9C, func_L01_0052EBD0, s2);
    }
    if ((u32)(*(s32 *)(obj + 0x74) - 0xE81) < 0x1AU) {
        func_L01_0052CB48(s1, 6);
        func_L00_005B0038(&D_00222A9C, func_L01_0052EBD0, s2);
    }
}
