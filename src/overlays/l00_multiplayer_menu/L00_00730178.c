/* cflags: -O1 -G8 -fschedule-insns -fschedule-insns2 */
#include "vu0.h"

extern u8 *D_L00_002233A4;
extern void func_L00_00770AD8(s32, s32);
extern void func_0015B370(void);
extern s32 func_0015A750(void);
extern void func_L00_0071B478(u8 *);
extern void func_L00_0071BE80(u8 *);

void func_L00_00730178(u8 *arg0) {
    s32 value0;
    u8 *ptr1;
    s32 value2;

    ptr1 = D_L00_002233A4;
    if (ptr1 != 0) {
        value2 = *(s32 *)(ptr1 + 0x44);
        value0 = value2;
    } else {
        value0 = 0;
    }
    func_L00_00770AD8(value0, 0);
    if (*(u8 *)(arg0 + 0x274) == 0) {
        if (*(u8 *)(arg0 + 0x112C) == 0) {
            func_0015B370();
            func_0015A750();
        }
    }
    func_L00_0071B478(arg0);
    func_L00_0071BE80(arg0);
}
