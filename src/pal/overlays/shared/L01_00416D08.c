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
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x8C8];
    f32 f2FB0;
} Owner;

typedef struct {
    s32 pad0[6];
    f32 f18;
    s32 pad1C[7];
} Level;

typedef struct {
    u8 pad0[0x30];
    vu0_q up;
    u8 pad40;
    u8 f41;
    u8 pad42[0x22];
    Owner *owner;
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

extern void func_00432E90(Trail *, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s16 func_0054BD48(s32, s32);
extern f32 func_005499E0(s32, s32, s32, s32);
extern Level *func_L00_007051E8(s32);
extern s32 func_L01_003EF2F8(vu0_q *, f32, f32, s32, Moby *, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Explosion of a shot: a trail burst, three to seven pieces thrown away from the ground, and a blast whose
 * size and kind come from the owner's upgrades. */
void func_L01_00416D08(Moby *moby, vu0_q forward) {
    Trail trail;
    vu0_q velocity;
    s32 count;
    s32 i;
    Vars *vars = moby->vars;
    s32 upgrades;

    trail = D_003A6320;
    trail.f38 = func_00472EB8(0.4f, 1.0f);
    if (vars->f41 != 0) {
        trail.f38 = trail.f38 * 0.5f;
    }
    trail.f34 = 1.0f;
    trail.f74 = 1.4f;
    trail.f20 = vars->up;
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
    count = func_00472E70(3, 7);
    for (i = 0; i < count; i++) {
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        vu0_q *up;
        s32 mode;
        u8 *piece;

        velocity = vu0_scale_xyz(forward, vu0_lit_x(0.0040000007f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(func_00472EB8(3.0f, 7.0f) * 0.020000001f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(func_00472EB8(5.0f, -5.0f) * 0.020000001f));
        up = &vars->up;
        velocity = vu0_scale_xyz(*up, vu0_lit_x(0.10000001f));
        mode = func_00472E40(3) ? 0 : 2;
        piece = func_00414308(&moby->pos, &velocity, func_00472E70(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= func_00472EB8(0.75f, 1.25f);
        }
    }
    upgrades = alpha_mod_installed_count(vars->owner->inventory, 5, 5);
    if (upgrades > 0) {
        s32 flags = 0x801;
        f32 size;
        Level level;

        if (func_0054BD48(vars->owner->inventory, 5) == 3) {
            flags = 0x800801;
        }
        if (func_0054BD48(vars->owner->inventory, 5) == 7) {
            flags |= 0x80;
        }
        if (func_0054BD48(vars->owner->inventory, 5) == 8) {
            flags |= 0x40;
        }
        if (func_0054BD48(vars->owner->inventory, 5) == 6) {
            flags |= 0x100;
        }
        if (func_0054BD48(vars->owner->inventory, 5) == 5) {
            flags |= 0x400;
        }
        size = func_005499E0(vars->owner->inventory, 5, 0, vars->owner->f2FB0) * 0.5f;
        level = *func_L00_007051E8(5);
        func_L01_003EF2F8(&moby->pos, level.f18 * upgrades + 1.0f, size, flags, moby, 0);
    }
}
