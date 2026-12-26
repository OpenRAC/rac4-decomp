/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0xC0];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 p0[0x250];
    vu0_q velocity;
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

extern Probe hoverbike_ground_probes_l02[3];
extern Contact hoverbike_work_l02;

extern f32 math_atan2_pal(f32, f32);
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

    if (!hoverbike_ground_probes_l02[0].fB9 && !hoverbike_ground_probes_l02[1].fB9 && !hoverbike_ground_probes_l02[2].fB9) {
        *pitch = -0.34906584f;
        return 0;
    }
    if (hoverbike_ground_probes_l02[0].fBB && hoverbike_ground_probes_l02[2].fBB) {
        *pitch = 0.0f;
    } else {
        same = 0;
        if (hoverbike_ground_probes_l02[0].fBB) {
            front = hoverbike_ground_probes_l02[1].fA0;
            same = 1;
        } else {
            front = hoverbike_ground_probes_l02[0].fA0;
        }
        if (hoverbike_ground_probes_l02[2].fBB) {
            back = hoverbike_ground_probes_l02[1].fA0;
            same = 1;
        } else {
            back = hoverbike_ground_probes_l02[2].fA0;
        }
        unit = vu0_sub_xyz(front, back);
        way = unit;
        if (!same && (hoverbike_ground_probes_l02[0].fB9 || hoverbike_ground_probes_l02[2].fB9)) {
            part = 0.75f;
            if (hoverbike_work_l02.f50) {
                part = 0.5f;
            }
            if (!hoverbike_ground_probes_l02[1].fB9) {
                if (!hoverbike_ground_probes_l02[0].fB9 || !hoverbike_ground_probes_l02[2].fB9) {
                    vu0_normalize(&unit);
                    share = hoverbike_ground_speed_fraction(moby, vehicle) * part;
                    way = vu0_lerp_xyz(unit, moby->fC0, vu0_float_x(share));
                }
            } else if (!hoverbike_ground_probes_l02[0].fB9 || !hoverbike_ground_probes_l02[2].fB9) {
                vu0_q other;

                vu0_normalize(&unit);
                share = hoverbike_ground_speed_fraction(moby, vehicle);
                if (!hoverbike_ground_probes_l02[0].fB9) {
                    other = vu0_sub_xyz(hoverbike_ground_probes_l02[1].fA0, back);
                } else {
                    other = vu0_sub_xyz(front, hoverbike_ground_probes_l02[1].fA0);
                }
                share *= part;
                way = vu0_lerp_xyz(unit, other, vu0_float_x(share));
            }
            {
                f32 speed = dot(vars->velocity, moby->fC0);

                if (speed * (vec_z(way) - vec_z(moby->fC0)) < 0.0f) {
                    share = part_of(speed, 0.48000002f);
                    share = fabs_asm(share);
                    share = share < 1.0f ? share : 1.0f;
                    share = share > 0.0f ? share : 0.0f;
                    part = 0.75f;
                    if (hoverbike_work_l02.f50) {
                        part = 0.25f;
                    }
                    way = vu0_lerp_xyz(way, moby->fC0, vu0_float_x(share * part));
                }
            }
        }
        *pitch = -math_atan2_pal(length_xy(way), vec_z(way));
    }
    return 1;
}
