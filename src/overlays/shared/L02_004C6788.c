/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 p20[0xC0 - 0x20];
    vu0_q fC0;
    u8 pD0[0x10];
    vu0_q fE0;
} Moby;

typedef struct {
    u8 p0[0x250];
    vu0_q f250;
    u8 p260[0x80];
    u8 f2E0;
} Vars;

typedef struct {
    u8 p0[0x170];
    Vars *vars;
    u8 p174[0x5A];
    u8 f1CE;
    u8 p1CF;
    f32 f1D0;
    f32 f1D4;
} Vehicle;

typedef struct {
    u8 p0[0x20];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    u8 p50[0x30];
    vu0_q f80;
    vu0_q f90;
    vu0_q fA0;
    f32 fB0;
    s32 fB4;
    u8 fB8;
    u8 fB9;
    u8 fBA;
    u8 fBB;
    u8 fBC;
    u8 pBD[3];
} Probe;

typedef struct {
    u8 p0[0x48];
    s32 f48;
    f32 f4C;
    u8 f50;
} Contact;

f32 D_00222150[3] = { 1.43f, -0.2f, -1.2f };
extern s32 D_00223450[2];
extern u8 D_0023EEC0[];
extern Probe D_0039AC30[3];
extern Contact D_0039AE70;
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 func_00445488(void);
extern void func_00453718(void *, const void *, u32);
extern f32 func_00474818(vu0_q, vu0_q, s32, s32, f32);
extern vu0_q func_004FE4E8(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern s32 func_L02_004C5920(s32);
extern s32 func_L02_004C5970(s32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void flat_direction(vu0_q *v) {
    *v = vu0_set_z(*v, vu0_const_x(0));
    vu0_normalize(v);
}

static __inline__ f32 part_of(s32 value, f32 parts) {
    return value / parts;
}

static __inline__ vu0_q upright(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/* Probes the ground at three places under a vehicle, notes which of them touch and what they stand on, and pushes the
 * vehicle off a wall it leans on. way is read before it is set, as on the disc: only its w is left. */
void func_L02_004C6788(Moby *moby, Vehicle *vehicle) {
    vu0_q way, up, low, high, small, fifth, fraction, two;
    Vars *vars = vehicle->vars;
    Probe *probe;
    s32 i;

    way = vu0_set_xy(way, moby->fC0);
    flat_direction(&way);
    D_0039AE70.f50 = 0;
    vars->f2E0 = 1;
    vehicle->f1CE = 0;
    up = vu0_neg_xyz(func_004FE4E8(D_00223450, upright(), moby->fE0, 1, 0.75f, 0.0f, 0));
    fraction = vu0_const_x(0x3E4CCCCD);
    probe = D_0039AC30;
    two = vu0_const_x(0x40000000);
    low = up;
    low = vu0_scale_xyz(low, vu0_const_x(0x3E800000));
    high = up;
    high = vu0_scale_xyz(high, two);
    small = up;
    small = vu0_scale_xyz(small, fraction);
    fifth = vu0_scale_apart_xyz(up, fraction);
    for (i = 0; i < 3; i++, probe++) {
        vu0_q from, to;

        from = vu0_sub_apart_xyz(vu0_add_apart_xyz(vu0_scale_apart_xyz(moby->fC0, vu0_load_x(D_00222150[i])), moby->f10), low);
        to = vu0_add_apart_xyz(from, high);
        probe->f80 = from;
        probe->f90 = to;
        probe->fB0 = func_00474818(from, to, 0x10B26, 0, 0.2f);
        probe->fB4 = func_00445488();
        probe->fB8 = probe->fB0 < 1.0f;
        func_00453718(probe, D_0023EEC0, 0x80);
        probe->fA0 = vu0_add_apart_xyz(vu0_lerp_xyz(probe->f80, probe->f90, vu0_load_x(probe->fB0)), small);
        if (probe->fB8 && !func_L02_004C5970(probe->fB4)) {
            probe->fB9 = vu0_lane_z(probe->f40) > 0.6f;
            if (probe->fB9) {
                if (probe->fB4 == 2 || probe->fB4 == 5 || probe->fB4 == 6) {
                    probe->fBA = 1;
                    D_0039AE70.f50 = 1;
                } else {
                    probe->fBA = 0;
                }
            } else {
                probe->fBA = 0;
            }
            probe->fBC = func_L02_004C5920(probe->fB4);
            if (probe->fBC) {
                vehicle->f1CE = 1;
                if (fabs_asm(vec_z(probe->f40)) > 0.01f) {
                    vu0_q push = probe->f40;
                    f32 speed, room;

                    flat_direction(&push);
                    speed = dot(vars->f250, push);
                    if (speed < 0.16666667f) {
                        room = 0.16666667f - speed;
                        speed = 0.0069444445f;
                        speed = room < speed ? room : speed;
                        vars->f250 = vu0_add_apart_xyz(vars->f250, vu0_scale_apart_xyz(push, vu0_float_x(speed)));
                    }
                }
            }
        } else {
            probe->fB4 = -1;
            probe->f20 = probe->fA0;
            probe->f30 = vu0_sub_apart_xyz(probe->fA0, fifth);
            probe->fB9 = 0;
            probe->fBA = 0;
            probe->fBC = 0;
        }
    }

    D_0039AC30[0].fBB = func_00441088(&D_0039AC30[1].f80, &D_0039AC30[0].f80, 6, 0, 0) != 0;
    D_0039AC30[2].fBB = func_00441088(&D_0039AC30[1].f80, &D_0039AC30[2].f80, 6, 0, 0) != 0;
    D_0039AC30[1].fBB = 0;
    D_0039AE70.f48 = 0;
    probe = D_0039AC30;
    for (i = 0; i < 3; i++, probe++) {
        if (probe->fB9) {
            D_0039AE70.f48++;
        } else if (probe->fBB) {
            D_0039AE70.f48++;
        }
    }
    D_0039AE70.f4C = part_of(D_0039AE70.f48, 3.0f);
    if (D_0039AE70.f48 != 0) {
        vars->f2E0 = 0;
    }
    vehicle->f1D0 = D_0039AC30[0].fB0;
    if (D_0039AE70.f48 == 0) {
        vehicle->f1D4 = 1.0f;
    } else {
        vehicle->f1D4 = 0.0f;
        probe = D_0039AC30;
        for (i = 0; i < 3; i++, probe++) {
            if (probe->fB8) {
                vehicle->f1D4 += probe->fB0;
            }
        }
        vehicle->f1D4 /= D_0039AE70.f48;
    }
}
