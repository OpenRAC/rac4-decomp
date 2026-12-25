/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Drive {
    vu0_q f0;
    char _p10[0x1C];
    f32 f2C;
} Drive;
typedef struct Last {
    char _p0[0x50];
    vu0_q f50;
} Last;
typedef struct Brake {
    char _p0[0x30];
    f32 f30;
} Brake;
typedef struct Body {
    vu0_q f0;
    s16 f10;
    char _p12[0x4E];
    Last f60;
    char _pC0[0xC0];
    Drive f180;
    char _p1B0[0x60];
    Brake f210;
} Body;
typedef struct Ship {
    char _p0[0x70];
    Body *f70;
    char _p74[0x20];
    s32 f94;
} Ship;

extern f32 D_0021E2C0[1];

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones(), squares = vu0_mul(v, v);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(squares, ones), saved));
}
/* Smooths a ship's velocity towards the way it moved this frame, and keeps its speed between the limit and what the brake allows. */
void func_L00_0058F020(Ship *ship) {
    Body *body = ship->f70;
    Brake *brake = &body->f210;
    Last *last = &body->f60;
    Drive *drive = &body->f180;

    if (body->f10 > 0) {

        f32 speed;

        drive->f0 = vu0_lerp_xyz(drive->f0, vu0_sub_xyz(body->f0, last->f50), vu0_load_x(D_0021E2C0[ship->f94]));
        speed = length(drive->f0);
        if (drive->f2C < speed) {
            speed = drive->f2C;
            drive->f0 = vu0_resize_at(&drive->f0, speed);
        } else if (speed < drive->f2C - brake->f30) {
            speed = drive->f2C - brake->f30;
            drive->f0 = vu0_resize_at(&drive->f0, speed);
        }
        brake->f30 = drive->f2C - speed;
    }
}
