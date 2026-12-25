/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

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

extern u8 D_00229D80[];
extern s32 D_0021EEA8[2];
s32 D_0021E568 = 0x1E;
s32 D_0021E570 = 10;
extern void func_00420190(Entry *, vu0_q *, s32, f32);
extern void func_0041FE98(Camera *, vu0_q *);
extern s32 func_0041FED0(Entry *, vu0_q *, s32);
extern f32 func_00420010(Camera *, f32);
extern s32 func_004426C8(vu0_q *, s32, s32, f32);
extern s32 func_00453D20(s16 *);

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
void func_00420248(Camera *cam, vu0_q *out) {
    State *v;
    Entry *entry;
    Frame *m;
    vu0_q target;
    vu0_q ground;
    vu0_q point;
    u8 *ratchet;
    s32 tilted;
    f32 angle;
    u8 flag;

    entry = (Entry *)(D_00229D80 + cam->player * 0x470);
    v = &cam->follow->state;
    m = &entry->frame;
    ratchet = (u8 *)entry + 0x150;
    tilted = 0;
    if (dot(m->f20, m->up, vu0_ones()) < 0.999f || D_0021EEA8[0] != 0) {
        tilted = 1;
    }
    if ((u8)tilted) {
        v->tilted = 1;
        if (D_0021EEA8[0] != 0) {
            v->tilt_frames = (D_0021E570 * 5 + 2) / 6;
        } else if (v->tilt_frames <= 0) {
            v->tilt_frames = (D_0021E568 * 5 + 2) / 6;
        } else {
            v->tilt_frames += 2;
            v->tilt_frames = v->tilt_frames > (D_0021E568 * 5 + 2) / 6 ? (D_0021E568 * 5 + 2) / 6 : v->tilt_frames;
        }
    }
    if (*(s16 *)(ratchet + 0x124) != 0 || D_0021EEA8[0] != 0 || (v->tilted != 0 && *(s16 *)(ratchet + 0x122) != 0)) {
        v->height = vu0_scale_xyz(m->up, vu0_float_x(dot(v->offset, m->up, vu0_ones())));
        v->start = v->height;
        *out = v->height;
        if (v->mode == 5 || v->mode == 6 || v->mode == 7 || v->mode == 3) {
            func_00420190(entry, &v->target, 1, 1.5f);
        }
    }
    func_0041FE98(cam, &target);
    if (*(s32 *)(ratchet + 0x100) == 0x76) {
        *out = vu0_scale_xyz(m->up, vu0_float_x(dot(v->offset, m->up, vu0_ones())));
        v->offset = vu0_sub_xyz(v->offset, *out);
        *out = vu0_scale_xyz(m->up, vu0_float_x(dot(m->up, v->f60, vu0_ones())));
        v->height = *out;
        if (v->mode != 11) {
            v->mode = 11;
            cam->view_from = cam->position;
            {
                Follow *follow = cam->follow;

                follow->ease_frames = 75;
                follow->ease_rate = 1.0f / follow->ease_frames;
            }
        }
        return;
    }
    switch (v->mode) {
    case 2:
        if (*(s32 *)(ratchet + 0x100) == 0x11 ||
            (ratchet[0x12A] != 0 && *(f32 *)(ratchet + 0x114) > 0.2f &&
             ((angle = func_00420010(cam, v->fD0)) < -0.01f || angle > 1.5707964f))) {
            v->mode = 1;
            v->blend_frames = 10;
            v->blend_rate = 1.0f / v->blend_frames;
        }
        flag = 0;
        if (*(s16 *)(ratchet + 0x120) != 0 && (ratchet[0x12A] == 0 || *(s16 *)(ratchet + 0x128) >= 16)) {
            flag = 1;
        } else if (func_0041FED0(entry, &ground, 1) != 1) {
            flag = 1;
        } else if (dot(ground, m->up, vu0_ones()) < length(v->height, vu0_ones())) {
            flag = 1;
        }
        if (flag) {
            *out = v->height;
            v->offset = vu0_sub_xyz(target, vu0_scale_xyz(m->up, vu0_float_x(dot(target, m->up, vu0_ones()))));
        } else {
            func_0041FED0(entry, &point, 1);
            *out = vu0_scale_xyz(m->up, vu0_float_x(dot(point, m->up, vu0_ones())));
            v->offset = vu0_sub_xyz(point, *out);
        }
        break;
    case 3:
    case 5:
    case 6:
    case 7:
        v->height = vu0_lerp_xyz(v->target, v->start, vu0_float_x(v->rise_frames * v->rise_rate));
        if (v->rise_tick == 0 && func_004426C8(&cam->f30, 0x1002, 0, 0.2f)) {
            v->rise_tick = 1;
            v->target = v->height;
        }
        *out = v->height;
        v->offset = vu0_sub_xyz(target, vu0_scale_xyz(m->up, vu0_float_x(dot(target, m->up, vu0_ones()))));
        if (func_00453D20(&v->rise_frames)) {
            if (v->mode == 9) {
                v->mode = 10;
                v->rise_frames = 25;
                v->start = v->height;
                v->target = vu0_sub_xyz(v->start, vu0_scale_xyz(m->up, vu0_load_x(v->rise_height)));
            } else if (v->mode == 6) {
                v->mode = 7;
                v->rise_frames = 29;
                v->target = v->start;
                v->start = v->height;
            } else {
                v->mode = 4;
                v->blend_frames = 20;
                v->blend_rate = 1.0f / v->blend_frames;
            }
        }
        break;
    case 8:
        *out = v->height;
        v->offset = vu0_sub_xyz(target, vu0_scale_xyz(m->up, vu0_float_x(dot(target, m->up, vu0_ones()))));
        break;
    case 9:
    case 10:
        *out = vu0_scale_xyz(m->up, vu0_float_x(dot(target, m->up, vu0_ones())));
        v->offset = vu0_sub_xyz(target, *out);
        *out = vu0_lerp_xyz(*out, v->start, vu0_const_x(0x3F000000));
        break;
    default:
        *out = vu0_scale_xyz(m->up, vu0_float_x(dot(target, m->up, vu0_ones())));
        v->offset = vu0_sub_xyz(target, *out);
        break;
    }
}
