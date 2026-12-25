/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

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

extern Trail D_003A6320;

extern void func_00432E90(Trail *, s32);
extern vu0_q func_L01_005A3798(Moby *, s32);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32,
                         s32, s32, s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return vu0_join(xy, zw);
}

static __inline__ void scale_by(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

/* Explosion of a shot: a trail burst, and three to seven pieces thrown away from the ground, with a flash. */
void exploding_moby_burst_spawn(Moby *moby) {
    Trail trail;
    vu0_q velocity;
    s32 piece_count;
    s32 i;
    f32 speed;

    trail = D_003A6320;
    speed = 0.20000002f;
    trail.f38 = func_00472EB8(0.4f, 1.0f);
    trail.f34 = 1.0f;
    trail.f74 = 1.4f;
    trail.f20 = func_L01_005A3798(moby, 0);
    trail.f30 = 10.0f;
    trail.f42 = 0x23;
    trail.f40 = 0x2D;
    trail.f70 = 2;
    trail.f4C = 0.45f;
    trail.f48 = 0x28;
    trail.f3E = 0xA;
    trail.f4A = 0xF;
    trail.f3C = 0xF;
    trail.f50 = 2.0f;
    trail.f0 = moby->pos;
    func_00432E90(&trail, 5);
    piece_count = func_00472E70(3, 7);
    for (i = 0; i < piece_count; i++) {
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = vu0_scale_xyz(func_L01_005A3798(moby, 0), vu0_float_x(speed * 0.020000001f));
        a = *(vu0_q *)(basis + 0x20);
        scale_by(&a, vu0_float_x(func_00472EB8(3.0f, 7.0f) * 0.020000001f));
        velocity = a;
        b = *(vu0_q *)(basis + 0x10);
        scale_by(&b, vu0_float_x(func_00472EB8(5.0f, -5.0f) * 0.020000001f));
        velocity = b;
        velocity = vu0_scale_xyz(func_L01_005A3798(moby, 0), vu0_lit_x(0.10000001f));
        mode = func_00472E40(3) ? 0 : 2;
        piece = func_00414308(&moby->pos, &velocity, func_00472E70(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= func_00472EB8(0.75f, 1.25f);
        }
    }
    func_0047BC58(moby, 0xF, up_axis(), 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                  0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
}
