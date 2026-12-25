/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0xC0];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 p0[0x250];
    vu0_q f250;
} Vars;

typedef struct {
    u8 p0[0x170];
    Vars *vars;
} Vehicle;

typedef struct {
    u8 p0[0xA0];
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

extern Probe D_L02_0039AC30[3];
extern Contact D_L02_0039AE70;

extern f32 func_00454208(f32, f32);
extern f32 hoverbike_ground_speed_fraction(Moby *, Vehicle *);

static __inline__ f32 part_of(f32 value, f32 whole) {
    return value / whole;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);

    saved[1] = root;
    return vu0_read_x(root);
}

/* The pitch of a vehicle's body from the ground under its probes; 0 while no probe stands on level ground. */
s32 hoverbike_get_ground_pitch(Moby *moby, Vehicle *vehicle, f32 *pitch) {
    vu0_q front, back, way, unit;
    Vars *vars = vehicle->vars;
    s32 same;
    f32 part, share;

    if (!D_L02_0039AC30[0].fB9 && !D_L02_0039AC30[1].fB9 && !D_L02_0039AC30[2].fB9) {
        *pitch = -0.34906584f;
        return 0;
    }
    if (D_L02_0039AC30[0].fBB && D_L02_0039AC30[2].fBB) {
        *pitch = 0.0f;
    } else {
        same = 0;
        if (D_L02_0039AC30[0].fBB) {
            front = D_L02_0039AC30[1].fA0;
            same = 1;
        } else {
            front = D_L02_0039AC30[0].fA0;
        }
        if (D_L02_0039AC30[2].fBB) {
            back = D_L02_0039AC30[1].fA0;
            same = 1;
        } else {
            back = D_L02_0039AC30[2].fA0;
        }
        unit = vu0_sub_xyz(front, back);
        way = unit;
        if (!same && (D_L02_0039AC30[0].fB9 || D_L02_0039AC30[2].fB9)) {
            part = 0.75f;
            if (D_L02_0039AE70.f50) {
                part = 0.5f;
            }
            if (!D_L02_0039AC30[1].fB9) {
                if (!D_L02_0039AC30[0].fB9 || !D_L02_0039AC30[2].fB9) {
                    vu0_normalize(&unit);
                    share = hoverbike_ground_speed_fraction(moby, vehicle) * part;
                    way = vu0_lerp_xyz(unit, moby->fC0, vu0_float_x(share));
                }
            } else if (!D_L02_0039AC30[0].fB9 || !D_L02_0039AC30[2].fB9) {
                vu0_q other;

                vu0_normalize(&unit);
                share = hoverbike_ground_speed_fraction(moby, vehicle);
                if (!D_L02_0039AC30[0].fB9) {
                    other = vu0_sub_xyz(D_L02_0039AC30[1].fA0, back);
                } else {
                    other = vu0_sub_xyz(front, D_L02_0039AC30[1].fA0);
                }
                share *= part;
                way = vu0_lerp_xyz(unit, other, vu0_float_x(share));
            }
            {
                f32 speed = dot(vars->f250, moby->fC0);

                if (speed * (vec_z(way) - vec_z(moby->fC0)) < 0.0f) {
                    share = part_of(speed, 0.48000002f);
                    share = fabs_asm(share);
                    share = share < 1.0f ? share : 1.0f;
                    share = share > 0.0f ? share : 0.0f;
                    part = 0.75f;
                    if (D_L02_0039AE70.f50) {
                        part = 0.25f;
                    }
                    way = vu0_lerp_xyz(way, moby->fC0, vu0_float_x(share * part));
                }
            }
        }
        *pitch = -func_00454208(length_xy(way), vec_z(way));
    }
    return 1;
}
