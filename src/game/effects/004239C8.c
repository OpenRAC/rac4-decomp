/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 D_0021E5FC = 0x273538;
s32 D_0021E600 = 0x263438;
extern s32 current_level;
extern u8 *D_00270918[];
extern void func_004726D8(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *func_004945C0(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns two sprites flying upward from a point, coloured per level. */
void func_004239C8(u8 *moby, void *position) {
    vu0_q velocity;
    s32 i;
    s32 color;
    f32 size, rotation;
    u8 *particle;
    u8 *vars = *(u8 **)(moby + 0xAC);

    for (i = 1; i >= 0; i--) {
        func_004726D8(&velocity, 0.016666668f, 0.041666668f);
        if (vars[0xBE] == 0) {
            f32 z = fabs_asm(vu0_lane_z(velocity)) + rand_range(*(f32 *)(vars + 0xA4) * 3.5f, *(f32 *)(vars + 0xA4) * 5.25f) * 0.016666668f;

            velocity = vu0_set_z(velocity, vu0_float_x(z));
        } else {
            f32 speed = rand_range(*(f32 *)(vars + 0xA4) * 3.5f, *(f32 *)(vars + 0xA4) * 5.25f) * 0.016666668f;

            velocity = vu0_add_xyz(vu0_scale_xyz(*(vu0_q *)vars, vu0_float_x(speed)), velocity);
        }
        rotation = 15.6f;
        size = rand_range(0.06f, 0.22f);
        color = rand_below(3) ? D_0021E600 : D_0021E5FC;
        switch (current_level) {
        case 32:
            color = rand_below(3) ? 0x364E4E : 0x688383;
            rotation = *(f32 *)(vars + 0xA8);
            break;
        case 41:
            color = rand_below(3) ? 0x605129 : 0x5A523E;
            break;
        case 42:
            color = rand_below(3) ? 0x263438 : 0x273538;
            break;
        }
        particle = func_004945C0(position, &velocity, rand_int(90, 150), color, -2, 127, 127, size * 210000.0f, size * 210000.0f, rotation * 0.000277777785f, 0);
        if (particle) {
            particle[2] = D_00270918[0x61][rand_below(3) + 10];
            particle[3] = 68;
        }
    }
}
