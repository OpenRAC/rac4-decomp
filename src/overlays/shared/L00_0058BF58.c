/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
    f32 fD0;
} Leg;

typedef struct {
    vu0_q f0;
    u8 pad10[0x50];
    Leg leg;
    u8 pad140[0x40];
    vu0_q f180;
    vu0_q f190;
    u8 pad1A0[0x10];
    f32 f1B0;
    u8 pad1B4[0x7C];
    vu0_q f230;
    u8 pad240[0x20];
    s32 f260;
} Body;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x30];
    Body *body;
    u8 pad74[0x12];
    s16 f86;
    u8 pad88[0xC];
    s32 f94;
} Rider;

typedef struct {
    u8 pad0[0x40];
    vu0_q position;
    u8 pad50[0x30];
    vu0_q axis;
    u8 pad90[0x3E0];
} Seat;

extern Seat D_0022CBD0[];

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Puts a rider that is not away back on the axis of its seat: the two ends of its line, then the body by the same step. */
void func_L00_0058BF58(Rider *rider) {
    if (rider->f86 == 0) {
        Seat *seat = &D_0022CBD0[rider->f94];
        Body *body = rider->body;
        Leg *leg = &body->leg;
        vu0_q axis = vu0_scale_xyz(seat->axis, vu0_const_x(0xBF800000));
        vu0_q place = seat->position;
        vu0_q moved;
        vu0_q near;
        vu0_q away;
        f32 depth;

        leg->f0 = place;
        body->leg.f60 = place;
        depth = dot(place, axis);
        leg->f90 = vu0_zero_r();
        leg->fA0 = vu0_zero_r();
        leg->f10 = vu0_scale_xyz(axis, vu0_float_x(depth));
        away = vu0_scale_xyz(axis, vu0_load_x(leg->fD0));
        leg->fC0 = vu0_zero_r();
        near = vu0_scale_xyz(axis, vu0_load_x(body->f1B0));
        leg->f50 = vu0_add_xyz(near, leg->f0);
        leg->fB0 = vu0_add_xyz(away, leg->f0);
        body->leg.f40 = body->leg.fB0;
        moved = vu0_sub_xyz(rider->f30, leg->f50);
        body->f180 = moved;
        body->f190 = moved;
        body->f0 = rider->f30;
        body->f230 = vu0_add_xyz(body->leg.f50, moved);
        body->f260 = 0;
    }
}
