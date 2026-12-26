/* cflags: @divpad -mvu0-use-vf0-vf12 -fno-strict-aliasing -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    f32 v[3];
} Row;

/* The settings of the listeners' waves; two of each. */
typedef struct {
    u8 pad00[0x68];
    u16 layer_textures;
    u8 pad6A[2];
    f32 f6C[2][3];
    f32 min_streak_lengths[2];
    u8 pad8C[0xC];
    f32 f98[2][3];
    f32 slip_scales[2][3];
    f32 fC8[2][2];
} ScreenLayerSettings;

extern s32 game_frame_count;
extern ScreenLayerSettings screen_layer_settings;
/* The settings in use; each level that shares this code keeps its own pointer here. */
ScreenLayerSettings *active_screen_layer_settings[1] = { &screen_layer_settings };
extern f32 screen_layer_drift[2];
extern f32 screen_layer_phases[2];
extern f32 screen_layer_previous_phases[2];
extern Vec2 screen_layer_roll_vector;
extern s32 screen_layer_step_frame;
extern f32 D_002230CC;
extern vu0_q camera_basis[];
extern vu0_q screen_layer_motion_vectors[];
extern Vec2 screen_layer_tile_positions[][2];
extern Row D_00336540[];
extern Row D_00336558[];
extern Row D_00336570[];
extern Row D_00336588[];
extern Row D_003365A0[];
extern f32 lerp_float(f32, f32, f32);

/* The dot product of two vectors. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return saved[0];
}

/* Sets one of three numbers. */
static __inline__ void put(Row *row, s32 j, f32 value) {
    row->v[j] = value;
}

/* Reads one of three numbers. */
static __inline__ f32 get(const Row *row, s32 j) {
    return row->v[j];
}

/* The place of one of three numbers. */
static __inline__ f32 *at(Row *row, s32 j) {
    return &row->v[j];
}

/* Adds a scaled vector to a sum. */
static __inline__ void add_to(vu0_q *sum, const vu0_q *v, f32 scale) {
    *sum = vu0_add_xyz(*sum, vu0_scale_xyz(*v, vu0_float_x(scale)));
}

/* The place of number j of row i. */
static __inline__ f32 *at3(Row *rows, s32 i, s32 j) {
    return &rows[i].v[j];
}

/* Works out the axes, speeds and slip of both waves and, once a frame, moves their phases and texture offsets on. */
void screen_layers_update_wave_motion(void) {
    s32 i, j, k, m;
    f32 spent;

    if (active_screen_layer_settings[0]->layer_textures == 0) {
        if (game_frame_count > screen_layer_step_frame) {
            screen_layer_step_frame = game_frame_count;
        }
        return;
    }
    for (i = 0; i < 2; i++) {
        qzero_r(&screen_layer_motion_vectors[i]);
        for (j = 0; j < 3; j++) {
            add_to(&screen_layer_motion_vectors[i], &camera_basis[j], vu0_read_x(dot(*(vu0_q *)screen_layer_drift, vu0_scale_here(camera_basis[j], vu0_load_x(D_002230CC)))) * active_screen_layer_settings[0]->f98[i][j]);
        }
        for (m = 0; m < 3; m++) {
            vu0_store_x(at(&D_00336558[i], m), dot(camera_basis[m], screen_layer_motion_vectors[i]));
            if (m == 0) {
                *at(&D_003365A0[i], 0) = *at(&D_00336540[i], m) * active_screen_layer_settings[0]->f98[i][0];
            } else {
                *at(&D_00336570[i], m) = active_screen_layer_settings[0]->slip_scales[i][m] * (fabs_asm(get(&D_00336558[i], m)) / active_screen_layer_settings[0]->f98[i][m]);
                spent = get(&D_00336570[i], m);
                put(&D_00336588[i], m, active_screen_layer_settings[0]->f6C[i][m] - spent);
                put(&D_00336588[i], m, fmax_asm(get(&D_00336588[i], m), active_screen_layer_settings[0]->min_streak_lengths[i]));
                *at(&D_003365A0[i], m) = get(&D_00336540[i], m) * active_screen_layer_settings[0]->f98[i][m] * *at3(D_00336588, i, m);
            }
        }
    }
    if (game_frame_count > screen_layer_step_frame) {
        for (k = 0; k < 2; k++) {
            f32 scale[2];

            screen_layer_previous_phases[k] = screen_layer_phases[k];
            screen_layer_phases[k] += 10.0f - get(&D_00336558[k], 0) + get(&D_003365A0[k], 0);
            screen_layer_phases[k] -= (s32)screen_layer_phases[k];
            scale[0] = lerp_float(1.0f, active_screen_layer_settings[0]->f6C[k][2] / active_screen_layer_settings[0]->f6C[k][1], screen_layer_roll_vector.y);
            scale[1] = lerp_float(1.0f, active_screen_layer_settings[0]->f6C[k][2] / active_screen_layer_settings[0]->f6C[k][1], screen_layer_roll_vector.x);
            for (j = 0; j < 2; j++) {
                Vec2 step;
                f32 rate;
                f32 x, y;

                rate = (get(&D_00336558[k], 1) - get(&D_003365A0[k], 1)) * active_screen_layer_settings[0]->fC8[k][j];
                step.x = rate * screen_layer_roll_vector.x;
                step.y = rate * screen_layer_roll_vector.y;
                screen_layer_tile_positions[k][j].x += step.x * scale[0];
                screen_layer_tile_positions[k][j].y += step.y * scale[0];
                rate = (get(&D_00336558[k], 2) - get(&D_003365A0[k], 2)) * active_screen_layer_settings[0]->fC8[k][j];
                step.x = rate * screen_layer_roll_vector.y;
                step.y = rate * screen_layer_roll_vector.x;
                x = screen_layer_tile_positions[k][j].x - step.x * scale[1] + 10.0f;
                y = screen_layer_tile_positions[k][j].y + step.y * scale[1] + 10.0f;
                x -= (s32)x;
                y -= (s32)y;
                screen_layer_tile_positions[k][j].x = x + 2.0f;
                screen_layer_tile_positions[k][j].y = y + 2.0f;
            }
        }
        screen_layer_step_frame = game_frame_count;
    }
}
