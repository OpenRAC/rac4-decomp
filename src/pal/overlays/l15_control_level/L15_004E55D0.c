/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern Trail D_L15_003A21E0;
extern vu0_q D_L15_0023FFE0;
extern s32 D_00222C50[2];

extern void moby_damage_sphere(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void func_00430768(Trail *, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Explosion of a shot: a trail burst, and three to seven pieces thrown away from the ground. */
void func_L15_004E55D0__pal(Moby *moby, vu0_q *pos, f32 radius, f32 damage) {
    Trail trail;
    vu0_q velocity;
    s32 count;
    s32 i;

    if (damage > 0.0f) {
        moby_damage_sphere(moby, *pos, 0x801, 0, radius, damage, 1.0f, 1, 0);
    }
    trail = D_L15_003A21E0;
    trail.f38 = func_00472EB8(0.4f, 1.0f);
    trail.f34 = 1.0f;
    trail.f74 = 1.4f;
    trail.f20 = D_L15_0023FFE0;
    trail.f30 = 6.0f;
    trail.f42 = 0x23;
    trail.f40 = 0x2D;
    trail.f70 = 2;
    trail.f4C = 0.45f;
    trail.f48 = 0x28;
    trail.f3E = 0xA;
    trail.f4A = 0xF;
    trail.f3C = 0xF;
    trail.f50 = 2.0f;
    trail.f0 = *pos;
    func_00430768(&trail, 5, 0);
    count = func_00472E70(3, 7);
    for (i = 0; i < count; i++) {
        vu0_q *up = &D_L15_0023FFE0;
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = *(vu0_q *)D_00222C50;
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(func_00472EB8(3.0f, 7.0f) * 0.020000001f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(func_00472EB8(5.0f, -5.0f) * 0.020000001f));
        velocity = vu0_scale_xyz(*up, vu0_lit_x(0.10000001f));
        mode = func_00472E40(3) == 0;
        piece = func_00414308(&moby->pos, &velocity, func_00472E70(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= func_00472EB8(0.75f, 1.25f);
        }
    }
}
