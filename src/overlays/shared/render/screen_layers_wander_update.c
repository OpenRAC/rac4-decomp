/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 low[3];
    f32 high[3];
    u8 random_sign[3];
    u8 pad1B[5];
    f32 step;
    f32 accel;
    f32 max_speed;
    s16 goal_frames_min;
    s16 goal_frames_max;
    u8 pad30[0x28];
    f32 shake_amount;
    f32 shake_damping;
    s16 shake_damp_frames;
} LayerWanderSettings;

extern LayerWanderSettings screen_layer_settings;
LayerWanderSettings *active_screen_layer_settings = &screen_layer_settings;
extern s32 game_frame_count;
extern f32 screen_layer_drift[2];
extern f32 layer_wander_goal[2];
extern s32 screen_layers_wander_frame;
extern f32 screen_layers_wander_speed;
extern s32 screen_layers_next_goal_frame;
extern s32 screen_layers_shake_damp_timer;
extern f32 screen_layer_shake_offsets[][2];
extern const f32 screen_layer_shake_directions[][2];
extern s32 timer_tick(s32 *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void math_velocity_approach_accel(f32, f32, f32, f32, f32 *);

/* The length of the x, y and z of a vector. */
static __inline__ f32 length(vu0_q v, vu0_q ones) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), ones), saved));
}

/* A vector divided by a length. */
static __inline__ vu0_q divided(vu0_q v, f32 length) {
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(vu0_float_x(1.0f / length)));
    return v;
}

/* Lets the place of the background wander: picks a new goal after a random time, moves towards it, and shakes its four corners by random amounts that fade. */
void screen_layers_wander_update(void) {
    vu0_q ones, way, move, speed;
    f32 distance;
    s32 i, j;

    if (active_screen_layer_settings->goal_frames_max == 0) {
        return;
    }
    if (screen_layers_wander_frame >= game_frame_count && screen_layers_wander_frame - 15 < game_frame_count) {
        return;
    }
    screen_layers_wander_frame = game_frame_count;
    if (screen_layers_next_goal_frame < game_frame_count) {
        for (j = 0; j < 3; j++) {
            if (active_screen_layer_settings->random_sign[j] != 0) {
                layer_wander_goal[j] = rand_range_signed(active_screen_layer_settings->low[j], active_screen_layer_settings->high[j]);
            } else {
                layer_wander_goal[j] = rand_range(active_screen_layer_settings->low[j], active_screen_layer_settings->high[j]);
            }
        }
        if (screen_layers_next_goal_frame == 0) {
            *(vu0_q *)screen_layer_drift = *(vu0_q *)layer_wander_goal;
        }
        screen_layers_next_goal_frame = game_frame_count + rand_int(active_screen_layer_settings->goal_frames_min, active_screen_layer_settings->goal_frames_max);
    }
    ones = vu0_ones();
    way = vu0_sub_xyz(*(vu0_q *)layer_wander_goal, *(vu0_q *)screen_layer_drift);
    distance = length(way, ones);
    if (fabs_asm(distance) < 0.0001f) {
        *(vu0_q *)screen_layer_drift = *(vu0_q *)layer_wander_goal;
        screen_layers_wander_speed = 0.0f;
    }
    math_velocity_approach_accel(distance, active_screen_layer_settings->step, active_screen_layer_settings->accel, active_screen_layer_settings->max_speed, &screen_layers_wander_speed);
    speed = vu0_load_x(screen_layers_wander_speed);
    move = divided(way, distance);
    way = vu0_scale_xyz(move, speed);
    *(vu0_q *)screen_layer_drift = vu0_add_xyz(*(vu0_q *)screen_layer_drift, way);
    if (active_screen_layer_settings->shake_amount > 0.0f) {
        for (i = 0; i < 4; i++) {
            screen_layer_shake_offsets[i][0] += rand_range(0.0f, active_screen_layer_settings->shake_amount * screen_layer_shake_directions[i][0]);
            screen_layer_shake_offsets[i][1] += rand_range(0.0f, active_screen_layer_settings->shake_amount * screen_layer_shake_directions[i][1]);
        }
        if (timer_tick(&screen_layers_shake_damp_timer) != 0) {
            screen_layers_shake_damp_timer = active_screen_layer_settings->shake_damp_frames;
            for (i = 0; i < 4; i++) {
                screen_layer_shake_offsets[i][0] *= active_screen_layer_settings->shake_damping;
                screen_layer_shake_offsets[i][1] *= active_screen_layer_settings->shake_damping;
            }
        }
    }
}
