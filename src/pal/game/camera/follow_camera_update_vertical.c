/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    vu0_q up;
} Frame;

typedef struct {
    u8 pad0[0x60];
    Frame frame;
    u8 padA0[0x250 - 0xA0];
    s32 state;
    u8 pad254[0x264 - 0x254];
    f32 f264;
    u8 pad268[0x270 - 0x268];
    s16 h270;
    s16 h272;
    s16 h274;
    u8 pad276[2];
    s16 h278;
    u8 b27A;
} Entry;

typedef struct {
    vu0_q offset;
    vu0_q height;
    vu0_q start;
    vu0_q target;
    u8 pad40[0x20];
    vu0_q f60;
    u8 pad70[0x60];
    f32 fD0;
    u8 padD4[0x10];
    u8 mode;
    u8 padE5;
    s16 blend_frames;
    f32 blend_rate;
    f32 rise_rate;
    s32 rise_height;
    s16 rise_frames;
    u8 padF6;
    u8 rise_tick;
    u8 padF8[0x16];
    u8 tilted;
    s8 tilt_frames;
} State;

typedef struct {
    u8 pad0[0x20];
    s16 ease_frames;
    u8 pad22[0x22];
    f32 ease_rate;
    u8 pad48[0x18];
    State state;
} Follow;

typedef struct {
    vu0_q position;
    u8 pad10[0x20];
    vu0_q f30;
    vu0_q view_from;
    u8 pad50[0x20];
    Follow *follow;
    u8 pad74[0x20];
    s32 player;
} Camera;

extern u8 cameras[];
extern s32 D_0021EEA8[2];
s32 follow_camera_tilt_frames = 0x1E;
s32 follow_camera_tilt_frames_short = 10;
extern void camera_get_up_component_ahead(Entry *, vu0_q *, s32, f32);
extern void camera_get_target_position(Camera *, vu0_q *);
extern s32 camera_get_target_ground_point(Entry *, vu0_q *, s32);
extern f32 camera_get_pitch_to_target(Camera *, f32);
extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);
extern s32 timer_tick_short(s16 *);

static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q ones) {
    Vector sum;
    vu0_q products = vu0_mul(a, b);
    s32 acc;

    sum.q = vu0_sum_acc(products, ones, acc);
    return vu0_read_x(sum.q);
}

static __inline__ f32 length(vu0_q v, vu0_q ones) {
    vu0_q saved[2];

    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), ones, acc), saved));
}

/* Updates the vertical part of the follow camera: follows the hero along the up direction, with
 * the rise, ease and hold modes, and keeps the offset across the up direction. */
void follow_camera_update_vertical(Camera *camera, vu0_q *out) {
    State *state;
    Entry *view;
    Frame *frame;
    vu0_q target;
    vu0_q ground;
    vu0_q point;
    u8 *ratchet;
    s32 tilted;
    f32 angle;
    u8 flag;

    view = (Entry *)(cameras + camera->player * 0x470);
    state = &camera->follow->state;
    frame = &view->frame;
    ratchet = (u8 *)view + 0x150;
    tilted = 0;
    if (dot(frame->f20, frame->up, vu0_ones()) < 0.999f || D_0021EEA8[0] != 0) {
        tilted = 1;
    }
    if ((u8)tilted) {
        state->tilted = 1;
        if (D_0021EEA8[0] != 0) {
            state->tilt_frames = (follow_camera_tilt_frames_short * 5 + 2) / 6;
        } else if (state->tilt_frames <= 0) {
            state->tilt_frames = (follow_camera_tilt_frames * 5 + 2) / 6;
        } else {
            state->tilt_frames += 2;
            state->tilt_frames = state->tilt_frames > (follow_camera_tilt_frames * 5 + 2) / 6 ? (follow_camera_tilt_frames * 5 + 2) / 6 : state->tilt_frames;
        }
    }
    if (*(s16 *)(ratchet + 0x124) != 0 || D_0021EEA8[0] != 0 || (state->tilted != 0 && *(s16 *)(ratchet + 0x122) != 0)) {
        state->height = vu0_scale_xyz(frame->up, vu0_float_x(dot(state->offset, frame->up, vu0_ones())));
        state->start = state->height;
        *out = state->height;
        if (state->mode == 5 || state->mode == 6 || state->mode == 7 || state->mode == 3) {
            camera_get_up_component_ahead(view, &state->target, 1, 1.5f);
        }
    }
    camera_get_target_position(camera, &target);
    if (*(s32 *)(ratchet + 0x100) == 0x76) {
        *out = vu0_scale_xyz(frame->up, vu0_float_x(dot(state->offset, frame->up, vu0_ones())));
        state->offset = vu0_sub_xyz(state->offset, *out);
        *out = vu0_scale_xyz(frame->up, vu0_float_x(dot(frame->up, state->f60, vu0_ones())));
        state->height = *out;
        if (state->mode != 11) {
            state->mode = 11;
            camera->view_from = camera->position;
            {
                Follow *follow = camera->follow;

                follow->ease_frames = 75;
                follow->ease_rate = 1.0f / follow->ease_frames;
            }
        }
        return;
    }
    switch (state->mode) {
    case 2:
        if (*(s32 *)(ratchet + 0x100) == 0x11 ||
            (ratchet[0x12A] != 0 && *(f32 *)(ratchet + 0x114) > 0.2f &&
             ((angle = camera_get_pitch_to_target(camera, state->fD0)) < -0.01f || angle > 1.5707964f))) {
            state->mode = 1;
            state->blend_frames = 10;
            state->blend_rate = 1.0f / state->blend_frames;
        }
        flag = 0;
        if (*(s16 *)(ratchet + 0x120) != 0 && (ratchet[0x12A] == 0 || *(s16 *)(ratchet + 0x128) >= 16)) {
            flag = 1;
        } else if (camera_get_target_ground_point(view, &ground, 1) != 1) {
            flag = 1;
        } else if (dot(ground, frame->up, vu0_ones()) < length(state->height, vu0_ones())) {
            flag = 1;
        }
        if (flag) {
            *out = state->height;
            state->offset = vu0_sub_xyz(target, vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones()))));
        } else {
            camera_get_target_ground_point(view, &point, 1);
            *out = vu0_scale_xyz(frame->up, vu0_float_x(dot(point, frame->up, vu0_ones())));
            state->offset = vu0_sub_xyz(point, *out);
        }
        break;
    case 3:
    case 5:
    case 6:
    case 7:
        state->height = vu0_lerp_xyz(state->target, state->start, vu0_float_x(state->rise_frames * state->rise_rate));
        if (state->rise_tick == 0 && coll_sphere_push(&camera->f30, 0x1002, 0, 0.2f)) {
            state->rise_tick = 1;
            state->target = state->height;
        }
        *out = state->height;
        state->offset = vu0_sub_xyz(target, vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones()))));
        if (timer_tick_short(&state->rise_frames)) {
            if (state->mode == 9) {
                state->mode = 10;
                state->rise_frames = 25;
                state->start = state->height;
                state->target = vu0_sub_xyz(state->start, vu0_scale_xyz(frame->up, vu0_load_x(state->rise_height)));
            } else if (state->mode == 6) {
                state->mode = 7;
                state->rise_frames = 29;
                state->target = state->start;
                state->start = state->height;
            } else {
                state->mode = 4;
                state->blend_frames = 20;
                state->blend_rate = 1.0f / state->blend_frames;
            }
        }
        break;
    case 8:
        *out = state->height;
        state->offset = vu0_sub_xyz(target, vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones()))));
        break;
    case 9:
    case 10:
        *out = vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones())));
        state->offset = vu0_sub_xyz(target, *out);
        *out = vu0_lerp_xyz(*out, state->start, vu0_const_x(0x3F000000));
        break;
    default:
        *out = vu0_scale_xyz(frame->up, vu0_float_x(dot(target, frame->up, vu0_ones())));
        state->offset = vu0_sub_xyz(target, *out);
        break;
    }
}
