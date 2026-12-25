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

extern Trail D_003A6320;
extern s32 D_00222C50[2];
extern s32 D_0021DE3C;

extern u8 *func_00476ED0(Moby *);
extern s32 func_L00_005A1078(void);
extern void func_00432E90(Trail *, s32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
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

/* Explosion of a shot: a trail burst, and three to seven pieces thrown away from the ground, with a burst and a flash. */
void func_L10_004AC3C0(Moby *moby) {
    Trail trail;
    vu0_q velocity;
    s32 piece_count;
    s32 i;
    vu0_q throw_velocity = *(vu0_q *)D_00222C50;
    u8 *owner = func_00476ED0(moby);
    vu0_q offset;

    if (owner != NULL) {
        throw_velocity = *(vu0_q *)(owner + 0x120);
    }
    offset = vu0_set_z(throw_velocity, vu0_const_x(0x4189999A));
    trail = D_003A6320;
    trail.f38 = func_00472EB8(8.0f, 20.0f);
    trail.f34 = 6.0f;
    trail.f74 = 8.0f;
    trail.f20 = up_axis();
    trail.f30 = 10.0f;
    trail.f42 = 0x46;
    trail.f40 = 0x6E;
    trail.f70 = 2;
    trail.f4C = 1.0f;
    trail.f4A = 0xF;
    trail.f48 = 0x28;
    trail.f3E = 0x14;
    trail.f3C = 0x1E;
    trail.f50 = 4.0f;
    trail.f0 = moby->pos;
    func_00432E90(&trail, 0x14);
    piece_count = func_00472E70(3, 7);
    for (i = 0; i < piece_count; i++) {
        vu0_q *v = &velocity;
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = trail.f20;
        scale_by(v, vu0_lit_x(0.0040000007f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(func_00472EB8(3.0f, 7.0f) * 0.020000001f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(func_00472EB8(10.0f, -10.0f) * 0.020000001f));
        velocity = vu0_scale_xyz(trail.f20, vu0_lit_x(0.10000001f));
        mode = func_00472E40(3) ? 0 : 2;
        piece = func_00414308(&trail.f0, v, func_00472E70(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= func_00472EB8(0.75f, 1.25f);
        }
    }
    explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                  0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  *(vu0_q *)D_00222C50);
    func_0047BFE0(moby, 0x1FFF, offset, 1, 0x14, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
    if (func_L00_005A1078() != 0 || D_0021DE3C == 1) {
        func_004E2EF0(0, 0x110, moby);
    } else {
        func_004E2EF0(0, 0, moby);
    }
}
