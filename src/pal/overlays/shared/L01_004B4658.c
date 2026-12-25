/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"

extern s32 func_L01_004B5B18(u8 *);
extern void func_L01_0059F3F8(void *, void *, s32, f32, f32);
extern s32 func_00487920(u8 *);
extern s32 func_L01_005767F8(s32, s32, s32);
extern void func_L01_004B5A80(void);
extern void func_L01_00598DF8(void *, s32, s32);
extern void func_00470970(void *, u32, s32, s32, s32);
extern void func_0047F5F8(u8 *);

/* Runs the three sub-object updates, then fades the moby's axes and tint by the counter at +0x686. */
void func_L01_004B4658(u8 *moby) {
    u8 *vars;
    s32 v;

    if (func_L01_004B5B18(moby) == 0) {
        vars = *(u8 **)(moby + 0xAC);
        func_L01_0059F3F8(moby, vars + 0x490, 0, 0.0432f, 0.43200004f);
        func_L01_0059F3F8(moby, vars + 0x510, 1, 0.0432f, 0.43200004f);
        func_L01_0059F3F8(moby, vars + 0x590, 3, 0.0432f, 0.43200004f);
        func_00487920(moby);
        if (vars[0x482] == 0) {
            func_L01_005767F8((s32)func_L01_004B5A80, (s32)moby, 0);
        }
        if (vars[0x686] != 0) {
            v = vars[0x686];
            func_L01_00598DF8(&v, 0xFF, 4);

            if ((vars[0x686] = *(u8 *)&v) < 0xFF) {
                vu0_q a = *(vu0_q *)(moby + 0xC0);
                vu0_q b = *(vu0_q *)(moby + 0xD0);
                vu0_q k = vu0_float_x((f32)v / 255.0f);
                a = vu0_scale_xyz(a, k);
                b = vu0_scale_xyz(b, k);
                *(vu0_q *)(moby + 0xC0) = a;
                *(vu0_q *)(moby + 0xD0) = b;
            }
            func_00470970(moby, 0xFF209010, 0xF, 0xF, 0);
            moby[0x23] = 0x46 - (v >> 3);
            *(u16 *)(moby + 0x36) |= 8;
        }
        if (*(s16 *)(moby + 0xBC) == 0x2468) {
            func_0047F5F8(moby);
        }
    }
}
