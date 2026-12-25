/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x30];
    f32 max_move;
    f32 move_scale[2];
    f32 max_turn;
    f32 turn_scale[2];
    f32 max_roll;
    f32 roll_scale;
} LayerDriftSettings;

typedef struct {
    f32 v[3];
} LayerOffset;

extern LayerDriftSettings D_004CD450;
LayerDriftSettings *D_002202F8 = &D_004CD450;
f32 D_00220308 = 6e-05f;
extern u8 D_0021DE31;
extern f32 D_00223020[2];
extern f32 D_00223030[2];
extern f32 D_00223040[2];
extern f32 D_00223050[2];
extern f32 D_002230B8;
extern f32 D_002230BC;
extern f32 D_002230C0;
extern LayerOffset D_00336540[];
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 func_00453958(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);

/* The dot product of the x, y and z of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* 1 when the vector is longer than the given length. */
static __inline__ s32 longer(vu0_q v, const f32 *length) {
    s32 r = 1;

    if (!(dot(v, v) > *length * *length)) {
        r = 0;
    }
    return r;
}


/* The address of one component of a layer offset. */
static __inline__ f32 *at(LayerOffset *row, s32 j) { return &row->v[j]; }
/* A vector made as long as a limit. */
static __inline__ vu0_q cut(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}


/* A second copy of cut: the vector resized to the given length. */
static __inline__ vu0_q cut2(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* The dot product of the x, y and z of two vectors. */
static __inline__ f32 dot_new(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_spent(vu0_mul(a, b), vu0_ones_here());
    return vu0_read_x(saved[0]);
}

/* Turns a movement of the camera into the drift of the background layers. */
void screen_layers_drift_update(vu0_q camera_position, vu0_q *camera_axes) {
    vu0_q turn, move, side;
    f32 roll;
    LayerDriftSettings *state;
    s32 i, j;
    f32 *row, *p;

    move = camera_position;
    move = vu0_sub_xyz(move, *(vu0_q *)D_00223020);
    if ((u8)longer(move, &D_002202F8->max_move)) {
        move = cut(move, D_002202F8->max_move);
    }
    *(vu0_q *)D_00223020 = camera_position;
    *(vu0_q *)D_00223050 = move;
    turn = camera_axes[0];
    turn = vu0_sub_xyz(turn, *(vu0_q *)D_00223030);
    if ((u8)longer(turn, &D_002202F8->max_turn)) {
        turn = cut2(turn, D_002202F8->max_turn);
    }
    *(vu0_q *)D_00223030 = camera_axes[0];
    side = vu0_sub_xyz(*(vu0_q *)D_00223040, vu0_scale_xyz(camera_axes[0], vu0_float_x(dot(*(vu0_q *)D_00223040, camera_axes[0]))));
    vu0_normalize(&side);
    roll = angle_sub(func_00453958(dot(camera_axes[2], side)), 1.5707964f);
    if (roll > 0.0f) {
        roll -= D_00220308;
        roll = fmax_asm(roll, 0.0f);
        state = D_002202F8; if (roll > state->max_roll) {
            roll = state->max_roll;
        }
    } else {
        roll += D_00220308;
        roll = fmin_asm(roll, 0.0f);
        state = D_002202F8; if (roll < -state->max_roll) {
            roll = -state->max_roll;
        }
    }
    if (roll != 0.0f) {
        roll *= state->roll_scale;
        if (dot(camera_axes[1], side) > 0.0f) {
            D_002230B8 = angle_sub(D_002230B8, roll);
        } else {
            D_002230B8 = angle_add(D_002230B8, roll);
        }
    }
    *(vu0_q *)D_00223040 = camera_axes[2];
    D_002230BC = math_cos(D_002230B8);
    D_002230C0 = math_sin(D_002230B8);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p = at(&D_00336540[i], j); *p = dot(*&camera_axes[j], *(vu0_q *)&move) * D_002202F8->move_scale[i];
            /* FAKEMATCH: row is never read. The test leaves no code, but its label ends the cse block, so both statements get their own copy of i * 4 and of D_002202F8. */
            if (j) { row = D_00336540[i].v; }
            *at(&D_00336540[i], j) += dot_new(*&camera_axes[j], *(vu0_q *)&turn) * D_002202F8->turn_scale[i];
        }
        /* FAKEMATCH: last resort, no instruction. One more use of the row size 12: global-alloc ranks it (5 uses, life 94) behind the table's address
         * (5 uses, life 84) and gives it $t6 for $t5; with 6 uses it goes first. No C form gives the sixth use. */
        __asm__("" : : "r"(sizeof(LayerOffset)));
    }
    if (D_0021DE31 != 0) {
        for (i = 0; i < 2; i++) {
            p = D_00336540[i].v; p[1] = -p[1];
        }
    }
}
