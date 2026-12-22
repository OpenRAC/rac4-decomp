/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern u8 D_L01_002239D0;
extern u8 *func_0046D428(s32, s32, s32);
extern void func_0046C978(u8 *, s32, u8 *);
extern f32 func_00472690(void);
extern vu0_q func_004FE8D8(u8 *, f32, f32);
extern void func_L01_004C66A0(s32, u8 *, u8 *, s32, f32);
extern void func_0046F220(u8 *, s32, s32);
extern s32 func_004E1F90(s32, s32, u8 *);
extern s32 func_L01_0056CDB0(u8 *);
extern s32 func_L01_0056E9D0(s32, u8 *);
extern void func_L01_0056E7F8(u8 *);
extern void func_L01_005A8928(u8 *);
extern s32 func_L01_00588B08(u8 *);
extern void func_00473A88(u8 *, s32, s32);
extern void func_0046BDD0(u8 *);

s32 func_L01_004C0838(u8 *arg0) {
    u8 scratch[0x20] __attribute__((aligned(16)));
    s32 value1;
    s32 value2;
    u8 *ptr3;
    u8 *ptr4;
    s32 value5;
    s32 value6;
    f32 scalar7;
    vu0_q vec8;
    s32 value9;
    s32 value10;
    s32 value11;

    ptr3 = *(u8 **)(arg0 + 0xAC);
    ptr4 = func_0046D428(0x20ED, 18, 8);
    if (ptr4 != 0) {
        ((void (*)(void))*(s32 *)(ptr4 + 0x4))();
        value5 = *(s32 *)(ptr3 + 0x4C8);
        value1 = value5;
    } else {
        value6 = *(s32 *)(ptr3 + 0x4C8);
        value1 = value6;
    }
    if (value1 != 0) {
        func_0046C978(arg0, 3, scratch);
        scalar7 = func_00472690();
        vec8 = func_004FE8D8(((u8 *)&D_L01_002239D0), 0.0833333358f, scalar7);
        *(vu0_q *)(scratch + 0x10) = vec8;
        *(vu0_q *)(scratch + 0x10) = vu0_set_z(vu0_from_quad(vec8), vu0_scalar(0x3D088889));
        func_L01_004C66A0(*(s32 *)(ptr3 + 0x4C8), scratch, (scratch + 0x10), 1, (f32)(*(u8 *)(ptr3 + 0x351)));
        *(s32 *)(ptr3 + 0x4C8) = 0;
    }
    value9 = *(s32 *)(ptr3 + 0x4C0);
    if (value9 != 0) {
        func_0046F220(arg0, value9, 5);
    }
    value10 = *(s32 *)(ptr3 + 0x4C4);
    if (value10 != 0) {
        func_0046F220(arg0, value10, 5);
    }
    func_004E1F90(12, 0, arg0);
    *(f32 *)(arg0 + 0x70) = *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24);
    func_L01_0056CDB0(arg0);
    value11 = *(s32 *)(ptr3 + 0x324);
    if (value11 != 0) {
        if (*(s32 *)(ptr3 + 0x320) != 0) {
            func_L01_0056E9D0(value11, arg0);
        }
    }
    func_L01_0056E7F8(arg0);
    func_L01_005A8928(arg0);
    if (*(u8 *)(ptr3 + 0x460) == 0) {
        *(u8 *)(ptr3 + 0x48B) = 0;
        func_L01_00588B08(arg0);
        func_00473A88(arg0, 16, -1);
        value2 = 0;
    } else {
        func_0046BDD0(arg0);
        value2 = 1;
    }
    return value2;
}
