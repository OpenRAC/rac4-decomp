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

extern LayerWanderSettings D_004CD450;
LayerWanderSettings *D_002202F8 = &D_004CD450;
extern s32 game_frame_count;
extern f32 D_00223060[2];
extern f32 layer_wander_goal[2];
extern s32 D_002230C8;
extern f32 D_002230D0;
extern s32 D_002230D4;
extern s32 D_002230D8;
extern f32 D_00336520[][2];
extern const f32 D_004CE7B8[][2];
extern s32 timer_tick(s32 *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void func_00476158(f32, f32, f32, f32, f32 *);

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

    if (D_002202F8->goal_frames_max == 0) {
        return;
    }
    if (D_002230C8 >= game_frame_count && D_002230C8 - 15 < game_frame_count) {
        return;
    }
    D_002230C8 = game_frame_count;
    if (D_002230D4 < game_frame_count) {
        for (j = 0; j < 3; j++) {
            if (D_002202F8->random_sign[j] != 0) {
                layer_wander_goal[j] = rand_range_signed(D_002202F8->low[j], D_002202F8->high[j]);
            } else {
                layer_wander_goal[j] = rand_range(D_002202F8->low[j], D_002202F8->high[j]);
            }
        }
        if (D_002230D4 == 0) {
            *(vu0_q *)D_00223060 = *(vu0_q *)layer_wander_goal;
        }
        D_002230D4 = game_frame_count + rand_int(D_002202F8->goal_frames_min, D_002202F8->goal_frames_max);
    }
    ones = vu0_ones();
    way = vu0_sub_xyz(*(vu0_q *)layer_wander_goal, *(vu0_q *)D_00223060);
    distance = length(way, ones);
    if (fabs_asm(distance) < 0.0001f) {
        *(vu0_q *)D_00223060 = *(vu0_q *)layer_wander_goal;
        D_002230D0 = 0.0f;
    }
    func_00476158(distance, D_002202F8->step, D_002202F8->accel, D_002202F8->max_speed, &D_002230D0);
    speed = vu0_load_x(D_002230D0);
    move = divided(way, distance);
    way = vu0_scale_xyz(move, speed);
    *(vu0_q *)D_00223060 = vu0_add_xyz(*(vu0_q *)D_00223060, way);
    if (D_002202F8->shake_amount > 0.0f) {
        for (i = 0; i < 4; i++) {
            D_00336520[i][0] += rand_range(0.0f, D_002202F8->shake_amount * D_004CE7B8[i][0]);
            D_00336520[i][1] += rand_range(0.0f, D_002202F8->shake_amount * D_004CE7B8[i][1]);
        }
        if (timer_tick(&D_002230D8) != 0) {
            D_002230D8 = D_002202F8->shake_damp_frames;
            for (i = 0; i < 4; i++) {
                D_00336520[i][0] *= D_002202F8->shake_damping;
                D_00336520[i][1] *= D_002202F8->shake_damping;
            }
        }
    }
}
