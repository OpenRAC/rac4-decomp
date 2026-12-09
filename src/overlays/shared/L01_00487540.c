#include "common.h"

#include "vu0.h"
extern void func_005A85F8(void *, s32, s32);
extern void func_L00_005EB750(void *, s32);
extern void func_L00_005FACC8(void *);
extern void func_L01_0059B5C0(void *, void *, s32, f32, f32);

/* Run the object's update calls unless its state is 7 or 9. */
void func_L01_00487540(u8 *arg0) {
    u8 v;
    u8 *s1;
    u8 *p;

    v = arg0[0x20];
    if (v != 9 && v != 7) {
        s1 = *(u8 **)(arg0 + 0xAC);
        func_L00_005EB750(arg0, 0);
        if ((arg0[0x34] ^ 1) & 1) {
            func_005A85F8(arg0, 5, -1);
        }
        p = *(u8 **)(s1 + 0x2C0);
        if (p != 0) {
            *(vu0_q *)(p + 0x10) = *(vu0_q *)(arg0 + 0x10);
        }
        func_L01_0059B5C0(arg0, s1 + 0x340, 1, 0.03f, 0.3f);
        func_L00_005FACC8(arg0);
    }
}
