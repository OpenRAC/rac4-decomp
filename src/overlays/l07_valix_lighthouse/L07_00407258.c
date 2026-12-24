/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

extern vu0_q D_L07_00391A70[];
extern s32 D_0022239C;
extern void func_L07_004075F0(void *);
extern void func_004493E8(s32 *, void (*)(u8 *), u8 *);
extern void func_L07_00407410(u8 *);
extern void func_00473A88(u8 *, s32, s32);

static __inline__ vu0_q set_x(vu0_q v, vu0_q s) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(s));
    return v;
}

static __inline__ vu0_q set_y(vu0_q v, vu0_q s) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* Sets the four corners of the trigger quad, then runs the trigger's state. */
void func_L07_00407258(u8 *object)
{
    vu0_q *m = D_L07_00391A70;
    vu0_q zero = vu0_const_x(0);
    vu0_q low, high;

    m[0] = set_x(m[0], zero);
    m[1] = set_x(m[1], zero);
    m[2] = set_x(m[2], zero);
    m[3] = set_x(m[3], zero);
    m[0] = vu0_set_z(m[0], vu0_const_x(0x40000000));
    m[1] = vu0_set_z(m[1], vu0_const_x(0x41000000));
    m[2] = vu0_set_z(m[2], vu0_const_x(0xC2BE0000));
    m[3] = vu0_set_z(m[3], vu0_const_x(0x42D20000));
    low = vu0_const_x(0x41200000);
    high = vu0_const_x(0x43FF0000);
    m[0] = set_y(m[0], low);
    m[1] = set_y(m[1], low);
    m[2] = set_y(m[2], high);
    m[3] = set_y(m[3], high);

    switch (object[0x20]) {
    case 0:
        object[0x30] = 0xFF;
        *(u16 *)(object + 0x34) |= 0x104;
        func_00473A88(object, 1, -1);
        break;
    case 1:
        func_L07_00407410(object);
        if (object[0xBE] & 4) {
            object[0xBE] &= ~4;
            func_00473A88(object, 2, -1);
        } else {
            func_004493E8(&D_0022239C, func_L07_004075F0, object);
        }
        break;
    case 2:
        func_L07_00407410(object);
        if (object[0xBE] & 4) {
            object[0xBE] &= ~4;
            func_00473A88(object, 1, -1);
        }
        break;
    }
}
