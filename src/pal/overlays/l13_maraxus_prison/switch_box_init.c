/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"

typedef struct { u8 pad0[0x24]; f32 scale; } Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q rows[3];
    vu0_q fF0;
} Moby;

typedef struct {
    s32 place;
    u8 pad4[0x10];
    s32 state_frames;
    s32 f18;
    f32 f1C;
    s32 spin_angle;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[7];
    u8 is_on;
    u8 pad34[0xC];
    s32 hold_frames;
} SwitchVars;

typedef struct { vu0_q rows[3]; } Rows;

typedef struct {
    Rows rows;
    vu0_q position;
    u8 pad40[0x30];
    vu0_q f70;
} Cuboid;

extern struct { Cuboid *places; } level_cuboids;
extern void matrix_normalize_rows_shared(vu0_q *);
extern void moby_update_bounds(void *);
extern void autoaim_table_remove(Moby *);
extern void func_00474368(Moby *, s32, s32);

/* The length of the vector. */
static inline f32 length_of(vu0_q v) {
    vu0_q saved[2];
    saved[1] = vu0_sqrt_slot_x(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), &saved[0]);
    return vu0_read_x(saved[1]);
}

/* First-frame set-up of a box-shaped moby: places it at its cuboid, scales its rows to the cuboid's size and starts it on or off. */
s32 switch_box_init(Moby *moby, SwitchVars *vars) {
    f32 length_a;
    f32 length_b;
    f32 both;
    vu0_q *rows;

    if (moby->state != 0) {
        return 0;
    }
    vars->f1C = 1.0f;
    vars->f28 = -1;
    vars->state_frames = 0;
    vars->spin_angle = 0;
    vars->f18 = 0;
    if (vars->hold_frames < 10) {
        vars->hold_frames = (s32)((f32)vars->hold_frames * 50.0f);
    } else {
        vars->hold_frames = (vars->hold_frames * 5 + 2) / 6;
    }
    moby->mode_flags |= 0x145;
    moby->position = level_cuboids.places[vars->place].position;
    moby->fF0 = level_cuboids.places[vars->place].f70;
    *(Rows *)moby->rows = level_cuboids.places[vars->place].rows;
    matrix_normalize_rows_shared(moby->rows);
    length_a = length_of(level_cuboids.places[vars->place].rows.rows[1]);
    length_b = length_of(level_cuboids.places[vars->place].rows.rows[2]);
    both = sqrt_asm(length_a * length_a + length_b * length_b);
    moby->scale = moby->class_->scale * both;
    rows = moby->rows;
    moby->rows[1] = vu0_scale_xyz(rows[1], vu0_float_x(length_a / both));
    moby->rows[2] = vu0_scale_xyz(rows[2], vu0_float_x(length_b / both));
    moby_update_bounds(moby);
    autoaim_table_remove(moby);
    if (vars->is_on != 0) {
        vars->f1C = 0.0f;
        func_00474368(moby, 1, 1);
    } else {
        vars->f1C = 1.0f;
        func_00474368(moby, 2, 1);
    }
    return 1;
}
