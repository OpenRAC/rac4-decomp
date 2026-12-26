/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

/* The vehicle's object: position f10, forward axis fC0, up axis fE0. */
typedef struct {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[0xC0 - 0x20];
    vu0_q fC0;
    u8 pD0[0x10];
    vu0_q up_direction;
} Moby;

/* f250 is the velocity, f2E0 is set while nothing touches the ground. */
typedef struct {
    u8 p0[0x250];
    vu0_q velocity;
    u8 p260[0x80];
    u8 airborne;
} HoverbikeGroundVars;

typedef struct {
    u8 net_id[0x170];
    HoverbikeGroundVars *vehicle;
    u8 p174[0x5A];
    u8 no_jump;
    u8 p1CF;
    f32 f1D0;
    f32 f1D4;
} Vehicle;

/*
 * One probe: f80 and f90 are the ends of its ray, fB0 the part of the ray up
 * to the ground, fA0 the point there and f40 the ground's normal. fB4 is the
 * kind of ground, fB8 whether the ray hit, fB9 whether the ground is level.
 */
typedef struct {
    u8 p0[0x20];
    vu0_q f20;
    vu0_q f30;
    vu0_q normal;
    u8 p50[0x30];
    vu0_q start;
    vu0_q end;
    vu0_q point;
    f32 fraction;
    s32 surface;
    u8 hit;
    u8 floor;
    u8 slippery;
    u8 blocked;
    u8 low_bounce;
    u8 pBD[3];
} GroundProbe;

/* What the three probes found together: f48 of them stand, f4C is their share. */
typedef struct {
    u8 p0[0x48];
    s32 contacts;
    f32 contact_fraction;
    u8 slippery;
} GroundContacts;

f32 hoverbike_probe_offsets[3] = { 1.43f, -0.2f, -1.2f };
extern s32 D_00223220[2];
extern u8 coll_hit[];
extern GroundProbe hoverbike_ground_probes_l02[3];
extern GroundContacts hoverbike_work_l02;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern void copy_aligned(void *, const void *, u32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, s32, f32);
extern vu0_q vector_turn_toward(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern s32 hoverbike_surface_is_low_bounce(s32);
extern s32 hoverbike_surface_is_hazard(s32);

/* Dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The share value has in a number of parts. */
static __inline__ f32 part_of(s32 value, f32 parts) {
    return value / parts;
}

/* The hardware vector constant turned by one lane. */
static __inline__ vu0_q upright(void) {
    vu0_q axis[1];

    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/*
 * Drops the z part of a vector and makes its length 1.
 *
 * SN GCC orders the two constants that it keeps on the stack (the zero below
 * and the ones of vu0_normalize) by a hash that includes this file's name and
 * the line of vu0_const_x. With the name L02_004C8350.c the order is the
 * disc's when that line is 107 or a little later, and wrong at 76 to 106.
 */
static __inline__ void flat_direction(vu0_q *v) {
    *v = vu0_set_z(*v, vu0_const_x(0));
    vu0_normalize(v);
}

/* Probes the ground at three places under a vehicle, notes which of them touch and what they stand on, and pushes the
 * vehicle off a wall it leans on. way is read before it is set, as on the disc: only its w is left. */
void hoverbike_probe_ground(Moby *moby, Vehicle *bike_vars) {
    vu0_q way, up, low, high, small, fifth, fraction, two;
    HoverbikeGroundVars *vars = bike_vars->vehicle;
    GroundProbe *probe;
    s32 i;

    way = vu0_set_xy(way, moby->fC0);
    flat_direction(&way);
    hoverbike_work_l02.slippery = 0;
    vars->airborne = 1;
    bike_vars->no_jump = 0;
    up = vu0_neg_xyz(vector_turn_toward(D_00223220, upright(), moby->up_direction, 1, 0.75f, 0.0f, 0));
    fraction = vu0_const_x(0x3E4CCCCD);
    probe = hoverbike_ground_probes_l02;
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

        from = vu0_sub_apart_xyz(vu0_add_apart_xyz(vu0_scale_apart_xyz(moby->fC0, vu0_load_x(hoverbike_probe_offsets[i])), moby->position), low);
        to = vu0_add_apart_xyz(from, high);
        probe->start = from;
        probe->end = to;
        probe->fraction = collision_sweep_sphere(from, to, 0x10B26, 0, 0.2f);
        probe->surface = collision_hit_material();
        probe->hit = probe->fraction < 1.0f;
        copy_aligned(probe, coll_hit, 0x80);
        probe->point = vu0_add_apart_xyz(vu0_lerp_xyz(probe->start, probe->end, vu0_load_x(probe->fraction)), small);
        if (probe->hit && !hoverbike_surface_is_hazard(probe->surface)) {
            probe->floor = vu0_lane_z(probe->normal) > 0.6f;
            if (probe->floor) {
                if (probe->surface == 2 || probe->surface == 5 || probe->surface == 6) {
                    probe->slippery = 1;
                    hoverbike_work_l02.slippery = 1;
                } else {
                    probe->slippery = 0;
                }
            } else {
                probe->slippery = 0;
            }
            probe->low_bounce = hoverbike_surface_is_low_bounce(probe->surface);
            if (probe->low_bounce) {
                bike_vars->no_jump = 1;
                if (fabs_asm(vec_z(probe->normal)) > 0.01f) {
                    vu0_q push = probe->normal;
                    f32 speed, room;

                    flat_direction(&push);
                    speed = dot(vars->velocity, push);
                    if (speed < 0.20000002f) {
                        room = 0.20000002f - speed;
                        speed = 0.010000001f;
                        speed = room < speed ? room : speed;
                        vars->velocity = vu0_add_apart_xyz(vars->velocity, vu0_scale_apart_xyz(push, vu0_float_x(speed)));
                    }
                }
            }
        } else {
            probe->surface = -1;
            probe->f20 = probe->point;
            probe->f30 = vu0_sub_apart_xyz(probe->point, fifth);
            probe->floor = 0;
            probe->slippery = 0;
            probe->low_bounce = 0;
        }
    }

    hoverbike_ground_probes_l02[0].blocked = coll_test_line(&hoverbike_ground_probes_l02[1].start, &hoverbike_ground_probes_l02[0].start, 6, 0, 0) != 0;
    hoverbike_ground_probes_l02[2].blocked = coll_test_line(&hoverbike_ground_probes_l02[1].start, &hoverbike_ground_probes_l02[2].start, 6, 0, 0) != 0;
    hoverbike_ground_probes_l02[1].blocked = 0;
    hoverbike_work_l02.contacts = 0;
    probe = hoverbike_ground_probes_l02;
    for (i = 0; i < 3; i++, probe++) {
        if (probe->floor) {
            hoverbike_work_l02.contacts++;
        } else if (probe->blocked) {
            hoverbike_work_l02.contacts++;
        }
    }
    hoverbike_work_l02.contact_fraction = part_of(hoverbike_work_l02.contacts, 3.0f);
    if (hoverbike_work_l02.contacts != 0) {
        vars->airborne = 0;
    }
    bike_vars->f1D0 = hoverbike_ground_probes_l02[0].fraction;
    if (hoverbike_work_l02.contacts == 0) {
        bike_vars->f1D4 = 1.0f;
    } else {
        bike_vars->f1D4 = 0.0f;
        probe = hoverbike_ground_probes_l02;
        for (i = 0; i < 3; i++, probe++) {
            if (probe->hit) {
                bike_vars->f1D4 += probe->fraction;
            }
        }
        bike_vars->f1D4 /= hoverbike_work_l02.contacts;
    }
}
