/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct { u8 pad0[0x24]; f32 f24; } Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x3A];
    f32 f70;
    u8 pad74[0x4C];
    vu0_q rows[3];
    vu0_q fF0;
} Moby;

typedef struct {
    s32 place;
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
    f32 f1C;
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[7];
    u8 f33;
    u8 pad34[0xC];
    s32 f40;
} Vars;

typedef struct { vu0_q rows[3]; } Rows;

typedef struct {
    Rows rows;
    vu0_q position;
    u8 pad40[0x30];
    vu0_q f70;
} Place;

extern struct { Place *places; } D_00222A20;
extern void func_L01_00656A28(vu0_q *);
extern void moby_update_bounds(void *);
extern void func_L13_00500640(Moby *);
extern void func_00474368(Moby *, s32, s32);

/* The length of the vector. */
static inline f32 length_of(vu0_q v) {
    vu0_q saved[2];
    saved[1] = vu0_sqrt_slot_x(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), &saved[0]);
    return vu0_read_x(saved[1]);
}

/* First-frame set-up of a box-shaped moby: places it at its cuboid, scales its rows to the cuboid's size and starts it on or off. */
s32 func_L13_00459FC8(Moby *moby, Vars *vars) {
    f32 length_a;
    f32 length_b;
    f32 both;
    vu0_q *rows;

    if (moby->state != 0) {
        return 0;
    }
    vars->f1C = 1.0f;
    vars->f28 = -1;
    vars->f14 = 0;
    vars->f20 = 0;
    vars->f18 = 0;
    if (vars->f40 < 10) {
        vars->f40 = (s32)((f32)vars->f40 * 50.0f);
    } else {
        vars->f40 = (vars->f40 * 5 + 2) / 6;
    }
    moby->f34 |= 0x145;
    moby->position = D_00222A20.places[vars->place].position;
    moby->fF0 = D_00222A20.places[vars->place].f70;
    *(Rows *)moby->rows = D_00222A20.places[vars->place].rows;
    func_L01_00656A28(moby->rows);
    length_a = length_of(D_00222A20.places[vars->place].rows.rows[1]);
    length_b = length_of(D_00222A20.places[vars->place].rows.rows[2]);
    both = sqrt_asm(length_a * length_a + length_b * length_b);
    moby->f70 = moby->class_->f24 * both;
    rows = moby->rows;
    moby->rows[1] = vu0_scale_xyz(rows[1], vu0_float_x(length_a / both));
    moby->rows[2] = vu0_scale_xyz(rows[2], vu0_float_x(length_b / both));
    moby_update_bounds(moby);
    func_L13_00500640(moby);
    if (vars->f33 != 0) {
        vars->f1C = 0.0f;
        func_00474368(moby, 1, 1);
    } else {
        vars->f1C = 1.0f;
        func_00474368(moby, 2, 1);
    }
    return 1;
}
