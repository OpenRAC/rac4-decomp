/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} Methods;

struct Player {
    u8 pad0[0x14];
    Methods *f14;
    u8 pad18[0x25B4];
    s32 f25CC;
    u8 pad25D0[0x9D];
    u8 f266D;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    vu0_q f20;
    u8 pad30[0x11];
    u8 f41;
    u8 pad42[0xA];
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[8];
    f32 f60;
    Player *f64;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

extern s32 D_0021DD9C;
extern void func_L01_00416548(Moby *, vu0_q, f32);
extern void func_L01_00416970(Moby *, vu0_q, vu0_q, f32, f32, f32);
extern void func_L01_00416B50(Moby *moby, vu0_q center, f32 width, f32 height, f32 time, f32 angle, f32 width_end, f32 height_end, s32 kind, s32 mode, s32 color, s32 color_end, s32 sides);
extern void func_L01_00417418(Moby *, vu0_q, f32);
extern void func_L01_00417CB0(Moby *);

static __inline__ s32 id_of(Player *player) {
    return player->f14->f4C(player);
}

static __inline__ f32 least(f32 a, f32 b) {
    return b < a ? b : a;
}

/* How far the end stands off: nothing for an owner in state 0x1D. */
static __inline__ f32 step_of(Player *owner) {
    f32 step = 0.02f;
    if (owner != 0 && owner->f25CC == 0x1D) {
        step = 0.0f;
    }
    return step;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Draws the beam between an object and its owner: a glow at the start, the line and two rings, or the short form. */
void func_L01_00416DF8(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q way, end, from;
    f32 size, step;

    if (vars->f64 != 0 && vars->f64->f266D != 0 && id_of(vars->f64) == D_0021DD9C) {
        from = vars->f10;
        way = vu0_sub_xyz(moby->f10, from);
    } else {
        from = vars->f20;
        way = vu0_sub_xyz(moby->f10, from);
    }
    step = step_of(vars->f64);
    if (vars->f64 != 0 && vars->f64->f266D != 0 && id_of(vars->f64) == D_0021DD9C) {
        end = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(step)), vars->f10);
    } else {
        end = vu0_add_xyz(vu0_scale_xyz(way, vu0_float_x(step)), vars->f20);
    }
    size = length(way);
    if (vars->f41 == 0) {
        func_L01_00416548(moby, end, 0.25f);
        func_L01_00416970(moby, end, moby->f10, vars->f60, vars->f4C, size);
        size = least(size, 30.0f);
        func_L01_00416B50(moby, end, size, 0.4f, vars->f60, vars->f54, 4.0f, 1.0f, 0x43, 2, 0x70ED, 0x2752, 8);
        func_L01_00416B50(moby, end, size, 0.8f, vars->f60, vars->f50, 2.0f, 0.2f, 0x53, 0, 0x4EFF, 0x38ED, 0x10);
    } else {
        func_L01_00417418(moby, end, 0.25f);
        func_L01_00417CB0(moby);
    }
}
