/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
extern int func_0047BDC0(vu0_q, f32, f32 *);
extern void func_L01_0059B5C0(u8 *, u8 *, s32, f32, f32);
extern f32 func_00453B58(f32, f32);

void func_L01_004CE2C0(u8 *obj)
{
    s32 i;
    u8 *p;
    vu0_q w = vu0_w_const(0x4060);
    if (func_0047BDC0(vu0_set_w(*(vu0_q *)(obj+0x10), w), 16.0f, NULL) == -1)
        return;
    p = *(u8 **)(obj+0xAC);
    if (*(u8 **)(p+12))
        *(f32 *)(p+0x90) = *(f32 *)(*(u8 **)(p+12)+0xF8);
    func_L01_0059B5C0(obj, p+0x30, 0, 1.0f, 1.0f);
    for (i=0; i<4; i++) {
        if (*(u8 **)(p+12))
            *(f32 *)(p+(i<<7)+0x110) = func_00453B58(6.28318548f, *(f32 *)(*(u8 **)(p+12)+0xF8));
        func_L01_0059B5C0(obj, p+((i<<7)+0xB0), i+1, 1.0f, 1.0f);
    }
    obj[0x55] = (obj[0x55] & 0x7F) | 0x20;
}
