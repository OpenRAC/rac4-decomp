/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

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

extern LayerDriftSettings screen_layer_settings;
LayerDriftSettings *active_screen_layer_settings = &screen_layer_settings;
f32 screen_layers_drift_roll_decay = 6e-05f;
extern u8 screen_mirror_enabled;
extern f32 screen_layers_last_camera_position[2];
extern f32 screen_layers_last_camera_front[2];
extern f32 screen_layers_last_camera_up[2];
extern f32 screen_layers_camera_movement[2];
extern f32 screen_layer_roll_angle;
extern f32 screen_layer_roll_vector;
extern f32 screen_layer_roll_sine;
extern LayerOffset D_00336540[];
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 fast_asin(f32);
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
    move = vu0_sub_xyz(move, *(vu0_q *)screen_layers_last_camera_position);
    if ((u8)longer(move, &active_screen_layer_settings->max_move)) {
        move = cut(move, active_screen_layer_settings->max_move);
    }
    *(vu0_q *)screen_layers_last_camera_position = camera_position;
    *(vu0_q *)screen_layers_camera_movement = move;
    turn = camera_axes[0];
    turn = vu0_sub_xyz(turn, *(vu0_q *)screen_layers_last_camera_front);
    if ((u8)longer(turn, &active_screen_layer_settings->max_turn)) {
        turn = cut2(turn, active_screen_layer_settings->max_turn);
    }
    *(vu0_q *)screen_layers_last_camera_front = camera_axes[0];
    side = vu0_sub_xyz(*(vu0_q *)screen_layers_last_camera_up, vu0_scale_xyz(camera_axes[0], vu0_float_x(dot(*(vu0_q *)screen_layers_last_camera_up, camera_axes[0]))));
    vu0_normalize(&side);
    roll = angle_sub(fast_asin(dot(camera_axes[2], side)), 1.5707964f);
    if (roll > 0.0f) {
        roll -= screen_layers_drift_roll_decay;
        roll = fmax_asm(roll, 0.0f);
        state = active_screen_layer_settings; if (roll > state->max_roll) {
            roll = state->max_roll;
        }
    } else {
        roll += screen_layers_drift_roll_decay;
        roll = fmin_asm(roll, 0.0f);
        state = active_screen_layer_settings; if (roll < -state->max_roll) {
            roll = -state->max_roll;
        }
    }
    if (roll != 0.0f) {
        roll *= state->roll_scale;
        if (dot(camera_axes[1], side) > 0.0f) {
            screen_layer_roll_angle = angle_sub(screen_layer_roll_angle, roll);
        } else {
            screen_layer_roll_angle = angle_add(screen_layer_roll_angle, roll);
        }
    }
    *(vu0_q *)screen_layers_last_camera_up = camera_axes[2];
    screen_layer_roll_vector = math_cos(screen_layer_roll_angle);
    screen_layer_roll_sine = math_sin(screen_layer_roll_angle);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p = at(&D_00336540[i], j); *p = dot(*&camera_axes[j], *(vu0_q *)&move) * active_screen_layer_settings->move_scale[i];
            /* FAKEMATCH: row is never read. The test leaves no code, but its label ends the cse block, so both statements get their own copy of i * 4 and of `active_screen_layer_settings`. */
            if (j) { row = D_00336540[i].v; }
            *at(&D_00336540[i], j) += dot_new(*&camera_axes[j], *(vu0_q *)&turn) * active_screen_layer_settings->turn_scale[i];
        }
        /* FAKEMATCH: last resort, no instruction. One more use of the row size 12: global-alloc ranks it (5 uses, life 94) behind the table's address
         * (5 uses, life 84) and gives it $t6 for $t5; with 6 uses it goes first. No C form gives the sixth use. */
        __asm__("" : : "r"(sizeof(LayerOffset)));
    }
    if (screen_mirror_enabled != 0) {
        for (i = 0; i < 2; i++) {
            p = D_00336540[i].v; p[1] = -p[1];
        }
    }
}
