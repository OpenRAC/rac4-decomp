/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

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
vu0_q *D_002225B4 = turret_barrel_directions;
extern s32 level_shot_color;
extern Kind shot_colors[];
extern f32 func_L01_0064EEA8(f32);
extern Moby *func_L01_004F7648(Moby *, void *, s32, vu0_q *, vu0_q *, s32, u32, f32, f32, f32, f32, f32);
extern void func_L01_004F7930(Moby *, s32);
extern s32 func_L01_00588720(Moby *);
extern s32 func_L01_00588858(s32, Moby *);
extern s32 sound_play_moby(s32, s32, void *);
extern u32 color_mix(u32, u32, f32);
extern Moby *func_L01_00441588(Moby *, vu0_q, vu0_q *, s32, u32, u32, f32, f32, f32);
extern void func_L01_00441938(Moby *, vu0_q, vu0_q *, f32, f32, f32, f32, s32, u32, u32);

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
Moby *func_L01_004FC5C8(Moby *moby, vu0_q point, s32 barrel, void *target) {
    Vars *vars = moby->vars;
    vu0_q direction = D_002225B4[barrel];
    Moby *shot = func_L01_004F7648(moby, target, barrel + 13, &direction, &point, -1, 0xFFFFFFFF, func_L01_0064EEA8(func_L01_0064EEA8(0.027777778f)), func_L01_0064EEA8(0.6666667f), 15.0f, vars->f59, vars->f5A);

    if (shot != 0) {
        Moby *flash;
        u32 inner;
        u32 outer;
        vu0_q front, offset;

        func_L01_004F7930(shot, level_shot_color);
        if (vars->f268 == 0xFF) {
            vars->f268 = func_L01_00588720(shot);
        } else {
            func_L01_00588858(vars->f268, shot);
        }
        sound_play_moby(2, 0, moby);
        inner = color_mix(shot_colors[level_shot_color].color | 0x80000000, 0x80808080, 0.25f);
        outer = color_mix(shot_colors[level_shot_color].color | 0xA0000000, 0xA0808080, 0.25f);
        offset = four(vu0_pair_const_q(0x3C23D70A, 0), vu0_pair_const_q(0, 0x3F800000));
        front = unit_of(D_002225B4[barrel]);
        flash = func_L01_00441588(moby, offset, &front, barrel + 13, inner, outer, 0.3f, 0.75f, 5.0f);
        if (flash != 0) {
            vu0_q back;

            inner = color_mix(shot_colors[level_shot_color].color | 0x20000000, 0x20808080, 0.5f);
            outer = color_mix(shot_colors[level_shot_color].color | 0x70000000, 0x70808080, 0.5f);
            back = four(vu0_pair_const_q(0xBF800000, 0), vu0_pair_const_q(0, 0));
            offset = four(vu0_pair_const_q(0xBD4CCCCD, 0), vu0_pair_const_q(0, 0x3F800000));
            func_L01_00441938(flash, offset, &back, 0.5f, 0.8f, 0.35f, 0.125f, barrel + 19, inner, outer);
        }
    }
    return shot;
}
