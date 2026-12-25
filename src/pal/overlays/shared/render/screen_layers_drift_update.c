/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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

extern LayerDriftSettings D_004CD750__pal;
LayerDriftSettings *D_002203B4__pal = &D_004CD750__pal;
f32 D_002203C4 = 6e-05f;
extern u8 D_0021DEB9;
extern f32 D_00223120[2];
extern f32 D_00223130[2];
extern f32 D_00223140[2];
extern f32 D_00223150[2];
extern f32 D_002231B8__pal;
extern f32 D_002231BC;
extern f32 D_002231C0;
extern LayerOffset D_00336540[];
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 func_00454170(f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ s32 longer(vu0_q v, const f32 *length) {
    s32 r = 1;

    if (!(dot(v, v) > *length * *length)) {
        r = 0;
    }
    return r;
}


static __inline__ f32 *at(LayerOffset *row, s32 j) { return &row->v[j]; }
/* A vector made as long as a limit. */
static __inline__ vu0_q cut(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}


static __inline__ vu0_q cut2(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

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
    move = vu0_sub_xyz(move, *(vu0_q *)D_00223120);
    if ((u8)longer(move, &D_002203B4__pal->max_move)) {
        move = cut(move, D_002203B4__pal->max_move);
    }
    *(vu0_q *)D_00223120 = camera_position;
    *(vu0_q *)D_00223150 = move;
    turn = camera_axes[0];
    turn = vu0_sub_xyz(turn, *(vu0_q *)D_00223130);
    if ((u8)longer(turn, &D_002203B4__pal->max_turn)) {
        turn = cut2(turn, D_002203B4__pal->max_turn);
    }
    *(vu0_q *)D_00223130 = camera_axes[0];
    side = vu0_sub_xyz(*(vu0_q *)D_00223140, vu0_scale_xyz(camera_axes[0], vu0_float_x(dot(*(vu0_q *)D_00223140, camera_axes[0]))));
    vu0_normalize(&side);
    roll = func_00454370(func_00454170(dot(camera_axes[2], side)), 1.5707964f);
    if (roll > 0.0f) {
        roll -= D_002203C4;
        roll = fmax_asm(roll, 0.0f);
        state = D_002203B4__pal; if (roll > state->max_roll) {
            roll = state->max_roll;
        }
    } else {
        roll += D_002203C4;
        roll = fmin_asm(roll, 0.0f);
        state = D_002203B4__pal; if (roll < -state->max_roll) {
            roll = -state->max_roll;
        }
    }
    if (roll != 0.0f) {
        roll *= state->roll_scale;
        if (dot(camera_axes[1], side) > 0.0f) {
            D_002231B8__pal = func_00454370(D_002231B8__pal, roll);
        } else {
            D_002231B8__pal = func_00454328(D_002231B8__pal, roll);
        }
    }
    *(vu0_q *)D_00223140 = camera_axes[2];
    D_002231BC = math_cos(D_002231B8__pal);
    D_002231C0 = math_sin(D_002231B8__pal);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p = at(&D_00336540[i], j); *p = dot(*&camera_axes[j], *(vu0_q *)&move) * D_002203B4__pal->move_scale[i];
            /* FAKEMATCH: row is never read. The test leaves no code, but its label ends the cse block, so both statements get their own copy of i * 4 and of D_002203B4__pal. */
            if (j) { row = D_00336540[i].v; }
            *at(&D_00336540[i], j) += dot_new(*&camera_axes[j], *(vu0_q *)&turn) * D_002203B4__pal->turn_scale[i];
        }
        /* FAKEMATCH: last resort, no instruction. One more use of the row size 12: global-alloc ranks it (5 uses, life 94) behind the table's address
         * (5 uses, life 84) and gives it $t6 for $t5; with 6 uses it goes first. No C form gives the sixth use. */
        __asm__("" : : "r"(sizeof(LayerOffset)));
    }
    if (D_0021DEB9 != 0) {
        for (i = 0; i < 2; i++) {
            p = D_00336540[i].v; p[1] = -p[1];
        }
    }
}
