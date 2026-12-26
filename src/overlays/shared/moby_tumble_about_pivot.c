/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Tilt {
    vu0_q turn;
    vu0_q spin;
    vu0_q pivot;
    u8 pad30[0x48 - 0x30];
    f32 rate;
} Tilt;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Tilt *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Moby;

extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);

/* Steps a moby's turn, moves the moby by it, and spins its basis about the pivot point. The address
   of the basis is a number here: the disc loads two of its rows again behind the stores to the stack. */
void moby_tumble_about_pivot(Moby *moby) {
    Tilt *vars = moby->vars;
    vu0_q *m;
    u32 where;
    vu0_q rows[3];
    vu0_q step, before, after, x, y, z;
    s32 state, acc;

    step = gravity_move_point(moby->pos, vars->turn, vars->rate);
    vars->turn = step;
    moby->pos = vu0_add_xyz(moby->pos, step);
    where = (u32)moby->basis;
    m = (vu0_q *)where;
    before = vu0_turn_acc(vars->pivot, m, acc);
    x = m[0];
    vu0_quat_rows(rows, vars->spin, state, acc);
    y = m[1];
    z = m[2];
    m[0] = vu0_quat_turn_row(x, state, acc);
    m[1] = vu0_quat_turn_row(y, state, acc);
    m[2] = vu0_quat_turn_row(z, state, acc);
    after = vu0_turn_acc(vars->pivot, m, acc);
    moby->pos = vu0_sub_xyz(moby->pos, vu0_sub_xyz(after, before));
}
