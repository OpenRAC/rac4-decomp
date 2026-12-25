/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0x59];
    u8 f59;
    u8 f5A;
    u8 pad5B[0x20D];
    s32 f268;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u32 color;
    u8 pad4[0xC];
} Kind;

extern vu0_q turret_barrel_directions[];
vu0_q *D_L01_00222664 = turret_barrel_directions;
extern s32 level_shot_color;
extern Kind D_L01_003BDE20[];
extern f32 func_L01_00653FD8(f32);
extern Moby *func_L01_004F9670(Moby *, void *, s32, vu0_q *, vu0_q *, s32, u32, f32, f32, f32, f32, f32);
extern void func_L01_004F9958(Moby *, s32);
extern s32 func_L01_0058CA00(Moby *);
extern s32 func_L01_0058CB38(s32, Moby *);
extern s32 func_004E2EF0(s32, s32, void *);
extern u32 func_00454480(u32, u32, f32);
extern Moby *func_L01_004425F0(Moby *, vu0_q, vu0_q *, s32, u32, u32, f32, f32, f32);
extern void func_L01_004429A0(Moby *, vu0_q, vu0_q *, f32, f32, f32, f32, s32, u32, u32);

/* A vector from its two halves. */
static __inline__ vu0_q four(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* Fires a shot from one of an object's barrels, with a flash and a flame in the shot's color. */
Moby *func_L01_004FE600(Moby *moby, vu0_q point, s32 barrel, void *target) {
    Vars *vars = moby->vars;
    vu0_q direction = D_L01_00222664[barrel];
    Moby *shot = func_L01_004F9670(moby, target, barrel + 13, &direction, &point, -1, 0xFFFFFFFF, func_L01_00653FD8(func_L01_00653FD8(0.040000003f)), func_L01_00653FD8(0.8000001f), 15.0f, vars->f59, vars->f5A);

    if (shot != 0) {
        Moby *flash;
        u32 inner;
        u32 outer;
        vu0_q front, offset;

        func_L01_004F9958(shot, level_shot_color);
        if (vars->f268 == 0xFF) {
            vars->f268 = func_L01_0058CA00(shot);
        } else {
            func_L01_0058CB38(vars->f268, shot);
        }
        func_004E2EF0(2, 0, moby);
        inner = func_00454480(D_L01_003BDE20[level_shot_color].color | 0x80000000, 0x80808080, 0.25f);
        outer = func_00454480(D_L01_003BDE20[level_shot_color].color | 0xA0000000, 0xA0808080, 0.25f);
        offset = four(vu0_pair_const_q(0x3C23D70A, 0), vu0_pair_const_q(0, 0x3F800000));
        front = unit_of(D_L01_00222664[barrel]);
        flash = func_L01_004425F0(moby, offset, &front, barrel + 13, inner, outer, 0.3f, 0.75f, 5.0f);
        if (flash != 0) {
            vu0_q back;

            inner = func_00454480(D_L01_003BDE20[level_shot_color].color | 0x20000000, 0x20808080, 0.5f);
            outer = func_00454480(D_L01_003BDE20[level_shot_color].color | 0x70000000, 0x70808080, 0.5f);
            back = four(vu0_pair_const_q(0xBF800000, 0), vu0_pair_const_q(0, 0));
            offset = four(vu0_pair_const_q(0xBD4CCCCD, 0), vu0_pair_const_q(0, 0x3F800000));
            func_L01_004429A0(flash, offset, &back, 0.5f, 0.8f, 0.35f, 0.125f, barrel + 19, inner, outer);
        }
    }
    return shot;
}
