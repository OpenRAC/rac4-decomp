/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

extern vu0_q *D_00222C10;
extern s32 *D_00222C14;
extern void *D_00222C18;
extern u8 D_003AC8C0[];

extern void func_0044DBE0(void *context, s32 texture);
extern void func_0044D960(void *, s32, s32, s32);
extern s32 func_00454480(s32, s32, f32);
extern void func_00453F30(void *, const void *, u32);
extern void func_0046D258(u8 *, s32, vu0_q *);
extern void func_0044E158(void *context, s32 flags);

static __inline__ u8 *entry(u8 *table, s32 i)
{
    return table + i * 0x20;
}

/* Draws the textured quad beside a moby in one of its first three states, grey at first and then fading in. */
void func_L01_00514958(u8 *moby)
{
    vu0_q at;

    if (moby[0x67] < 3) {
        u8 *data = *(u8 **)(moby + 0xAC);

        func_0044DBE0(&D_00222C10, 0x16);
        func_0044D960(&D_00222C10, 1, 1, 1);
        if (moby[0x67] < 2) {
            D_00222C14[0] = 0xFF808080;
            D_00222C14[1] = 0xFF808080;
            D_00222C14[2] = 0xFF808080;
            D_00222C14[3] = 0xFF808080;
        } else if (moby[0x67] == 2) {
            s32 color = func_00454480(0x808080, 0xFF808080, *(s32 *)(data + 0x1C) * (1.0f / 100.0f));

            D_00222C14[0] = color;
            D_00222C14[1] = color;
            D_00222C14[2] = color;
            D_00222C14[3] = color;
        }
        func_00453F30(D_00222C18, entry(D_003AC8C0, 3), 0x20);
        func_0046D258(moby, 1, &at);
        {
            vu0_q side;
            vu0_q up;
            vu0_q right;
            vu0_q corner;
            vu0_q four;

            at = vu0_add_z(at, vu0_const_x(0x3F800000));
            side = vu0_scale_xyz(*(vu0_q *)(moby + 0xD0), vu0_const_x(0x40600000));
            at = vu0_add_xyz(at, side);
            four = vu0_const_x(0x40800000);
            up = vu0_scale_xyz(*(vu0_q *)(moby + 0xE0), four);
            corner = vu0_add_xyz(at, up);
            right = vu0_scale_xyz(*(vu0_q *)(moby + 0xC0), four);
            D_00222C10[0] = vu0_add_xyz(corner, right);
            D_00222C10[1] = vu0_sub_xyz(corner, right);
            corner = vu0_sub_xyz(at, up);
            D_00222C10[2] = vu0_add_xyz(corner, right);
            D_00222C10[3] = vu0_sub_xyz(corner, right);
        }
        func_0044E158(&D_00222C10, 1);
    }
}
