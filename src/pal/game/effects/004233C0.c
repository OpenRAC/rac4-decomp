/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
extern void func_004232A0(const u32 *, u32 *, u32 *, s32 *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern u8 *D_00270A18[];


/* Spawns count spinning sprites of color kind mode at a position, moving along a direction with random extra speed; about one in three is a smaller, faint one. */
void func_004233C0(u8 *moby, vu0_q *position, s32 life, s32 count, s32 mode, vu0_q *direction, f32 speed, f32 start_size, f32 end_size, f32 gravity, f32 spread) {
    vu0_q velocity;
    vu0_q axis;
    u32 color1, color2;
    s32 flag;
    s32 alpha = 127;
    s32 smoky;
    s32 color;
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 mask = vars[0xBD];

    smoky = func_00472E40(3) == 0;
    if (smoky) {
        mode = 4;
        start_size *= 0.7f;
        end_size *= 0.7f;
        alpha = 48;
    }
    func_004232A0((const u32 *)&mode, &color1, &color2, &flag);
    if (vars[0xBE] == 0) {
        velocity = vu0_resize_copy(*direction, speed * 0.020000001f);
    } else {
        gravity = 0.0f;
        velocity = 0;
    }
    axis = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    if (count > 0) {
        do {
            u8 *particle;
            if (vars[0xBE] == 0) {
                vu0_q temp = vu0_scale_xyz(axis, vu0_float_x(func_00472EB8(0.2f, spread) * 0.020000001f));
                velocity = vu0_add_xyz(temp, velocity);
            }
            color = func_00472E40(2) ? color2 : color1;
            if (smoky) {
                color |= alpha << 24;
            } else {
                color |= vars[0xBC] << 24;
            }
            if (moby[0x20] == 2) {
                mask = 0;
            }
            particle = func_00495C00(position, &velocity, life, func_00472E70(-2, 2), color, color & ((mask << 24) | 0xFFFFFF),
                                     start_size * *(f32 *)(vars + 0xB8) * 210000.0f, end_size * *(f32 *)(vars + 0xB8) * 210000.0f, gravity, 0);
            if (particle) {
                particle[2] = smoky ? D_00270A18[0x61][4] : D_00270A18[4][0];
                particle[3] = 68;
            }
            --count;
        } while (count);
    }
}
