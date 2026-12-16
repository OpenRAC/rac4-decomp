/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
extern s32 func_L41_003E3898(u8 *);
extern int func_0047C6F8(vu0_q, f32, f32 *);
extern f32 func_00454328(f32, f32);
extern f32 func_004543B8(f32);
extern void func_L01_0059F8F8(u8 *, u8 *, s32, f32, f32);
extern f32 func_00454370(f32, f32);

void func_L41_003E3A48(u8 *obj)
{
    s32 active = func_L41_003E3898(obj);
    u8 *p = *(u8 **)(obj + 0xAC);
    u8 *other = *(u8 **)(p + 0x10);
    f32 angle;
    s32 i;
    if (other) {
        u8 *state = *(u8 **)(other + 0xAC);
        if (state) {
            if (active) *(u16 *)(state + 0x14) = 0;
            else *(u16 *)(state + 0x14) = 1;
        }
    }
    if (func_0047C6F8(vu0_set_w(*(vu0_q *)(obj + 0x10), vu0_w_const(0x4060)), 16.0f, NULL) == -1)
        return;
    if (active)
        *(f32 *)(p + 0x18) = func_004543B8(func_00454328(*(f32 *)(p + 0x18), 0.0157079641f));
    *(f32 *)(p + 0x80) = *(f32 *)(p + 0x18);
    func_L01_0059F8F8(obj, p + 0x20, 0, 1.0f, 1.0f);
    angle = func_00454370(6.28318548f, *(f32 *)(p + 0x18));
    for (i = 0; i < 4; i++) {
        *(f32 *)(p + (i << 7) + 0x100) = angle;
        func_L01_0059F8F8(obj, p + ((i << 7) + 0xA0), i + 1, 1.0f, 1.0f);
    }
    obj[0x55] = (obj[0x55] & 0x7F) | 0x20;
}
