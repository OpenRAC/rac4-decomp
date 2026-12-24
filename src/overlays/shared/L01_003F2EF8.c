/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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
    u8 pad0[0x24];
    s32 f24;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern Trail D_003A6320;

extern f32 func_004725D8(f32, f32);
extern void func_004329D8(Trail *, s32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Explosion of a shot: a trail burst, and a few pieces thrown along the ground's normal. */
void func_L01_003F2EF8(Moby *moby, vu0_q forward, vu0_q up) {
    Trail trail;
    vu0_q velocity;
    s16 grow;
    s16 fade;
    s32 count;
    s32 i;

    trail = D_003A6320;
    trail.f38 = func_004725D8(0.1f, 0.25f);
    trail.f34 = 0.4f;
    trail.f20 = up;
    trail.f42 = 0xF;
    trail.f74 = 1.4f;
    trail.f30 = 10.0f;
    trail.f70 = 2;
    trail.f4C = 5.0f;
    trail.f46 = 5;
    grow = 4;
    fade = 6;
    trail.f44 = 0xA;
    trail.f40 = 0x19;
    trail.f4A = 0xF;
    trail.f48 = 0x19;
    trail.f3E = grow;
    trail.f0 = moby->pos;
    trail.f3C = fade;
    trail.f50 = 1.0f;
    func_004329D8(&trail, 2);
    count = func_00472560(1);
    for (i = 0; i < count; i++) {
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = vu0_scale_xyz(forward, vu0_lit_x(0.002777778f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(func_004725D8(3.0f, 7.0f) * 0.016666668f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(func_004725D8(5.0f, -5.0f) * 0.016666668f));
        velocity = vu0_scale_xyz(up, vu0_lit_x(0.083333336f));
        mode = func_00472560(3) ? 0 : 2;
        piece = func_00414308(&moby->pos, &velocity, func_00472590(0x78, 0x96), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= func_004725D8(0.75f, 1.25f);
        }
    }
}
