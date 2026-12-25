/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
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
    u8 pad0[0x320];
    s32 f320;
    s32 f324;
    u8 pad328[0x28];
    u8 f350;
    u8 pad351[0xB];
    f32 center_height;
    u8 pad360[0x100];
    u8 f460;
    u8 pad461[0x2A];
    u8 f48B;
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
extern s32 D_L00_00222390[2];

extern void func_00432E90(Trail *, s32);
extern s32 explosion_spawn(vu0_q, f32, f32, f32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_004732B8(Moby *);
extern void func_L01_00596FA8(void *, Moby *, s32, f32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern void func_L01_005715B0(s32, Moby *);
extern void func_L01_005713D8(Moby *);
extern void func_L01_005ACCA0(Moby *);
extern void func_L01_0058CDE8(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void func_0046C6B0(Moby *);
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

/* Blows the enemy apart: an explosion, 3 to 7 flying pieces and area damage; then returns it to
   state 11 (returns 0) or deletes it (returns 1). */
s32 func_L01_004C5168(Moby *moby) {
    Trail trail;
    vu0_q velocity;
    s32 count;
    s32 i;
    vu0_q hit[3];
    s32 deleted;
    Vars *pvars = moby->vars;

    func_004732B8(moby);
    trail = D_003A6320;
    trail.f38 = func_00472EB8(0.4f, 1.0f);
    trail.f34 = 1.0f;
    trail.f74 = 1.4f;
    trail.f20 = up_axis();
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
    ((f32 *)&trail.f0)[2] += pvars->center_height;
    func_00432E90(&trail, 5);
    count = func_00472E70(3, 7);
    for (i = 0; i < count; i++) {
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
        velocity = vu0_scale_xyz(b, vu0_float_x(func_00472EB8(5.0f, -5.0f) * 0.020000001f));
        velocity = vu0_scale_xyz(trail.f20, vu0_lit_x(0.10000001f));
        mode = func_00472E40(3) ? 0 : 2;
        piece = func_00414308(&trail.f0, v, func_00472E70(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= func_00472EB8(0.75f, 1.25f);
        }
    }
    explosion_spawn(vu0_add_z(moby->pos, vu0_load_x(pvars->center_height)), 0.4f, 0.0f, 0.0f, 0, 0xF, 0xF, 0xF, 2.0f, 0xF, 0x1E, 3, 0, 1, 0, 0, 0, 0, 0x80800,
                  0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  *(vu0_q *)D_L00_00222390);
    func_L01_00596FA8(hit, moby, 0x801, pvars->f350);
    coll_test_sphere(&trail.f0, 2.0f, 0, moby, hit);
    func_004E2EF0(4, 0, moby);
    if (pvars->f324 != 0 && pvars->f320 != 0) {
        func_L01_005715B0(pvars->f324, moby);
    }
    func_L01_005713D8(moby);
    func_L01_005ACCA0(moby);
    if (pvars->f460 == 0) {
        pvars->f48B = 0;
        func_L01_0058CDE8(moby);
        func_00474368(moby, 0xB, -1);
        deleted = 0;
    } else {
        func_0046C6B0(moby);
        deleted = 1;
    }
    return deleted;
}
