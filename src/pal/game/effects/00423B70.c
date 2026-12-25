/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

s32 D_0021E67C = 0x273538;
s32 D_0021E680 = 0x263438;
extern s32 current_level;
extern u8 *D_00270A18[];
extern void func_00472FB8(void *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_00495140(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns two sprites flying upward from a point, coloured per level. */
void func_00423B70(u8 *moby, void *position) {
    vu0_q velocity;
    s32 i;
    s32 color;
    f32 size, rotation;
    u8 *particle;
    u8 *vars = *(u8 **)(moby + 0xAC);

    for (i = 1; i >= 0; i--) {
        func_00472FB8(&velocity, 0.020000001f, 0.050000004f);
        if (vars[0xBE] == 0) {
            f32 z = fabs_asm(vu0_lane_z(velocity)) + func_00472EB8(*(f32 *)(vars + 0xA4) * 3.5f, *(f32 *)(vars + 0xA4) * 5.25f) * 0.020000001f;

            velocity = vu0_set_z(velocity, vu0_float_x(z));
        } else {
            f32 speed = func_00472EB8(*(f32 *)(vars + 0xA4) * 3.5f, *(f32 *)(vars + 0xA4) * 5.25f) * 0.020000001f;

            velocity = vu0_add_xyz(vu0_scale_xyz(*(vu0_q *)vars, vu0_float_x(speed)), velocity);
        }
        rotation = 15.6f;
        size = func_00472EB8(0.06f, 0.22f);
        color = func_00472E40(3) ? D_0021E680 : D_0021E67C;
        switch (current_level) {
        case 32:
            color = func_00472E40(3) ? 0x364E4E : 0x688383;
            rotation = *(f32 *)(vars + 0xA8);
            break;
        case 41:
            color = func_00472E40(3) ? 0x605129 : 0x5A523E;
            break;
        case 42:
            color = func_00472E40(3) ? 0x263438 : 0x273538;
            break;
        }
        particle = func_00495140(position, &velocity, (func_00472E70(90, 150) * 5 + 2) / 6, color, -2, 127, 127, size * 210000.0f, size * 210000.0f, rotation * 0.00040000002f, 0);
        if (particle) {
            particle[2] = D_00270A18[0x61][func_00472E40(3) + 10];
            particle[3] = 68;
        }
    }
}
