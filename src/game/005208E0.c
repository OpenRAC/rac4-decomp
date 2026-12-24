/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"

extern f32 D_0021DDF4;
extern s32 D_0021DE10;
extern s32 D_00222010[2];
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern void func_00491B88(void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns ten particles rising at random spots round the hero, at the liquid surface
   height except on level 6. */
void func_005208E0(u8 *hero) {
    struct { f32 sin_cos[2]; u8 pad[8]; vu0_q position, velocity; } v;
    s32 i, size, life;
    f32 speed, angle, elevation, radius, speed_base, scale;
    s32 vf15;
    vu0_q place, step;

    for (i = 9; i >= 0; i--) {
        size = (s32)(func_004725D8(4200.0f, 7350.0f) / 1000.0f);
        life = (s32)(func_004725D8(21000.0f, 31500.001953125f) / 1000.0f);
        speed_base = D_0021DDF4;
        scale = *(f32 *)(hero + 0x25C4);
        speed = func_004725D8(speed_base * 0.15f * scale, speed_base * 0.7f * scale);
        place = *(vu0_q *)(hero + 0xA0);
        v.position = place;
        if (D_0021DE10 != 6) {
            step = vu0_scalar(*(s32 *)(hero + 0x2E4));
            place = vu0_set_z(place, step);
            v.position = place;
        }
        angle = func_00472690();
        elevation = func_004725D8(0.34906584f, 1.39626336f);
        radius = func_004725D8(0.05f, *(f32 *)(hero + 0x204) + 0.2f);
        v.velocity = func_004FE850(D_00222010, speed, angle, elevation);
        vu0_sin_cos(angle, v.sin_cos, vf15);
        step = vu0_from_quad(pcpyld_asm((vu0_q)0, vu0_xy_mixed(v.sin_cos[1] * radius, v.sin_cos[0] * radius)));
        v.position = vu0_add_xy(v.position, step);
        func_00491B88(&v.position, &v.velocity, 0x7000C0F0, 0x70F0, 0x28, size, life, 1);
    }
}
