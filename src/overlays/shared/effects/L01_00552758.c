/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 D_00222B20[2];
extern s32 D_00222B50[2];
extern u8 *D_00298958[];
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern void func_L01_00552480(void *, vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_005522C0(void *, vu0_q *, vu0_q *, vu0_q *, s32, f32, f32, f32, f32, s32, s32, f32);

/* Throws a burst at a point: optional spinning sprites, streaks, three flashes and, if wanted, ten sparks that drift along the direction. */
void func_L01_00552758(void *unused, vu0_q position, vu0_q direction, f32 size, s32 color, s32 end_color, s32 sprites,
                       s32 sparks) {
    s32 i;
    s32 j;
    vu0_q place;
    vu0_q drift;
    u8 *particle;

    if (sprites) {
        func_L01_00552480(D_00222B20, &position, NULL, 0, 2, 0x1E, 0x28, 3.0f, 5.5f, 5.0f, 7.5f, 0.06f, 0.12f, 20.0f);
    }
    func_L01_005522C0(D_00222B20, &position, (vu0_q *)D_00222B50, NULL, 5, 11.25f, 15.0f, 7.5f, 10.0f, 10, 15, 40.0f);
    for (i = 0; i < 3; i++) {
        s32 turn;

        func_00472798(&place, 0.0f, 0.25f);
        place = vu0_add_xyz(place, position);
        turn = rand_int(-2, 2);
        particle = func_00494FC8(&place, (vu0_q *)D_00222B50, 10, turn, color, end_color, 42000.0f, 84000.0f,
                                 rand_range(-1.4f, -2.4f), 0);
        if (particle != 0) {
            particle[2] = D_00298958[91][1];
            particle[3] = rand_below(3) != 0 ? 0x48 : 0x44;
        }
    }
    if (sparks) {
        f32 grow = size * 126000.0078125f;

        for (j = 0; j < 10; j++) {
            f32 along;
            f32 speed;
            f32 first;
            f32 spin;
            s32 life;

            func_00472798(&place, 0.0f, 0.15f);
            along = rand_range(0.0f, 0.5f) * size;
            place = vu0_add_xyz(vu0_scale_xyz(direction, vu0_float_x(along)), place);
            place = vu0_add_xyz(place, position);
            speed = rand_range(0.1f, 0.2f) * (1.0f / 60.0f);
            drift = vu0_scale_xyz(direction, vu0_float_x(speed));
            first = rand_range(0.21000001f, 0.36f) * 210000.0f * size;
            life = rand_int(20, 30);
            spin = rand_range(-4.9f, -8.400001f);
            particle = func_00494FC8(&place, &drift, life, rand_int(-2, 2), 0x7F404040, 0, first, grow, spin, 0);
            if (particle != 0) {
                particle[2] = D_00298958[4][0];
                particle[3] = rand_below(3) != 0 ? 0x48 : 0x44;
            }
        }
    }
}
