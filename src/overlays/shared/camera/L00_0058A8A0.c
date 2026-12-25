/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q q;
} Vector;

/* What the camera follows, with the springs that move it. */
typedef struct {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x20];
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    u8 pad70[0x20];
    vu0_q f90;
    vu0_q fA0;
    u8 padB0[0x20];
    f32 fD0;
    u8 padD4[0xF8 - 0xD4];
    u8 fF8;
    u8 fF9;
    u8 padFA[2];
    f32 fFC;
    f32 f100;
    f32 f104;
    f32 f108;
    s16 f10C;
    u8 pad10E[2];
    f32 f110;
    u8 pad114[0xC];
} Follow;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
} Tuning;

typedef struct {
    u8 pad0[0x60];
    Follow f60;
    Tuning f180;
    u8 pad1B4[0x24C - 0x1B4];
    f32 f24C;
    f32 f250;
    f32 f254;
} CameraData;

typedef struct {
    u8 pad0[0x70];
    CameraData *f70;
    u8 pad74[0x20];
    s32 f94;
} Camera;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    vu0_q f30;
    u8 pad40[0xB0];
} View;

typedef struct {
    u8 pad0[0xF0];
    s32 fF0;
    u8 padF4[0x10];
    s32 f104;
    u8 pad108[0x12B - 0x108];
    u8 f12B;
    u8 f12C;
    u8 pad12D[6];
    u8 f133;
} Control;

typedef struct {
    u8 pad0[0x50];
    Camera *f50;
    u8 pad54[0xC];
    View f60;
    Control f150;
    u8 pad284[0x470 - 0x284];
} Player;

extern Player mp_players[];
extern s32 D_002220D8[2];
extern vu0_q coll_hit_point[];
extern void func_0041FD80(Camera *, vu0_q *);
extern void func_00420130(Camera *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 func_00453568(void *);
extern void func_L00_005898E8(Camera *);
extern void camera_aim_spring(Camera *, vu0_q *);
extern void func_L00_0058DFF8(s32, f32, f32);
extern vu0_q func_L00_0059B800(vu0_q, vu0_q, vu0_q *, f32, f32, f32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

/* The length of a vector in x; the other lanes are 1. */
static __inline__ vu0_q length_in_ones(vu0_q v) {
    return vu0_sqrt_ones(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()));
}

/* The offset of 20 along an axis. */
static __inline__ vu0_q reach(vu0_q axis) {
    return vu0_scale_xyz(axis, vu0_const_x(0x41A00000));
}

/* Lifts v to other when it lies lower along the axis. */
static __inline__ void lift(vu0_q *v, vu0_q *other, vu0_q axis) {
    vu0_q saved[1];
    f32 there, here;
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*other, axis), vu0_ones(), acc);
    there = vu0_read_x(saved[0]);
    saved[0] = vu0_sum_acc(vu0_mul(*v, axis), vu0_ones(), acc);
    here = vu0_read_x(saved[0]);
    if (there > here) {
        *v = *other;
    }
}

/* Moves a player's follow camera for a frame: its springs ease the two parts of the offset, then it looks 20 up and 20 down
 * along the up axis and keeps the eye clear of what it finds there. */
void func_L00_0058A8A0(Camera *camera) {
    Vector hero, wanted, offset, start, end, flat, part;
    CameraData *data = camera->f70;
    Follow *follow = &data->f60;
    Tuning *tuning = &data->f180;
    Player *player = &mp_players[camera->f94];
    View *view = &player->f60;
    Control *control = &player->f150;
    vu0_q high, up;
    f32 clearance, distance, eye, share;
    CameraData *own;

    func_0041FD80(camera, &hero.q);
    func_L00_005898E8(camera);
    func_00420130(camera, &wanted.q);
    data->f60.f10 = wanted.q;
    up = vu0_scale_xyz(view->f30, vu0_float_x(dot(view->f30, follow->f60)));
    flat.q = follow->f60;
    flat.q = vu0_sub_xyz(flat.q, up);
    vu0_store_x(&follow->f110, length_in_ones(vu0_sub_xyz(up, follow->f10)));
    part.q = func_L00_0059B800(up, follow->f10, &follow->fA0, follow->f104, follow->f108, 0.0f);
    flat.q = func_L00_0059B800(flat.q, follow->f0, &follow->f90, follow->fFC, follow->f100, 0.0f);
    flat.q = vu0_add_xyz(flat.q, part.q);
    follow->f60 = flat.q;
    follow->f0 = vu0_add_xyz(follow->f0, follow->f10);
    offset.q = vu0_scale_xyz(view->f20, vu0_load_x(follow->fD0));
    if (follow->fF9) {
        follow->fF8++;
        follow->fF8 = (follow->f10C < follow->fF8) ? follow->f10C : follow->fF8;
        follow->f40 = vu0_add_xyz(offset.q, vu0_lerp_xyz(follow->f0, follow->f60, vu0_float_x((f32)follow->fF8 / (f32)follow->f10C)));
    } else {
        func_00453568(&follow->fF8);
        share = (f32)follow->fF8 / (f32)follow->f10C;
        follow->f40 = vu0_add_xyz(offset.q, vu0_lerp_xyz(follow->f0, follow->f60, vu0_float_x(share)));
    }
    camera_aim_spring(camera, &offset.q);
    if (control->f12C && control->f133) {
        offset.q = vu0_scale_xyz(view->f20, vu0_const_x(0x40000000));
    } else if (control->f12B == 1) {
        offset.q = vu0_scale_xyz(view->f20, vu0_const_x(0x3ECCCCCD));
    } else if (control->f104 == 17) {
        offset.q = 0;
    } else {
        offset.q = vu0_scale_xyz(view->f20, vu0_const_x(0x3F000000));
    }
    start.q = vu0_add_xyz(hero.q, offset.q);
    offset.q = vu0_scale_xyz(view->f20, vu0_load_x(tuning->f30));
    follow->f50 = vu0_add_xyz(offset.q, follow->f0);
    own = mp_players[camera->f94].f50->f70;
    clearance = own->f254 * own->f24C * (own->f250 - 1.0f) + 0.35f;
    end.q = reach(view->f20);
    end.q = vu0_add_xyz(start.q, end.q);
    if (coll_test_line(&start.q, &end.q, D_002220D8[camera->f94], control->fF0, 0)) {
        high = coll_hit_point[0];
    } else {
        high = end.q;
    }
    end.q = reach(view->f20);
    end.q = vu0_sub_xyz(start.q, end.q);
    if (coll_test_line(&start.q, &end.q, D_002220D8[camera->f94], control->fF0, 0)) {
        end.q = coll_hit_point[0];
    }
    distance = vu0_read_x(length(vu0_sub_xyz(end.q, high)));
    if (distance < clearance + clearance) {
        vu0_q middle = vu0_scale_xyz(vu0_add_xyz(high, end.q), vu0_const_x(0x3F000000));
        follow->f50 = middle;
        func_L00_0058DFF8(camera->f94, dot(vu0_sub_xyz(middle, follow->f0), view->f20), 0.006f);
        return;
    }
    distance = vu0_read_x(length(vu0_sub_xyz(high, follow->f0)));
    eye = tuning->f30;
    if (distance <= eye + clearance) {
        vu0_q middle = vu0_sub_xyz(high, vu0_scale_xyz(view->f20, vu0_float_x(clearance)));
        follow->f50 = middle;
        func_L00_0058DFF8(camera->f94, dot(vu0_sub_xyz(middle, follow->f0), view->f20), 0.006f);
        return;
    }
    lift(&end.q, &follow->f0, view->f30);
    offset.q = vu0_scale_xyz(view->f20, vu0_float_x(eye));
    follow->f50 = vu0_add_xyz(offset.q, end.q);
}
