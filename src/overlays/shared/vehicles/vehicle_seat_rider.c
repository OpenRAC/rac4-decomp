/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Hero {
    u8 pad000[0x20];
    vu0_q camera[4];
    u8 pad060[0xA0 - 0x60];
    vu0_q position;
    vu0_q angle;
    u8 pad0C0[0xE0 - 0xC0];
    vu0_q fE0;
    vu0_q fF0;
    u8 pad100[0x2EF0 - 0x100];
    Moby *moby;
} Hero;

typedef struct Seat {
    u8 pad000[0x2B8];
    Hero *rider;
} Seat;

typedef struct Vars {
    u8 pad000[0x268];
    Seat *seat;
} Vars;

typedef struct {
    vu0_q *point;
} SeatPoint;

extern vu0_q vehicle_rider_seat_offset[];
SeatPoint vehicle_rider_seat_offset_ptr = { vehicle_rider_seat_offset };

/* Builds the moby's three basis rows from three angles. */
static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_lanes_xy(vu0_call_c60(angle[0], vf15), sc);
    sx = sc[0];
    cx = sc[1];
    vu0_lanes_xy(vu0_call_c60(angle[1], vf15), sc);
    sy = sc[0];
    cy = sc[1];
    vu0_lanes_xy(vu0_call_c60(angle[2], vf15), sc);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}


/* Transforms a vector by a matrix. */
static __inline__ void turn_offset(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* Puts a vehicle's rider on its seat, turned as the vehicle is, and sets the point the rider looks from. */
void vehicle_seat_rider(Moby *vehicle) {
    Hero *rider = vehicle->vars->seat->rider;

    if (rider != 0) {
        vu0_q low = vu0_pair_const_q(0, 0);
        vu0_q high = vu0_pair_const_q(0x3F333333, 0);
        vu0_q offset = vu0_join(low, high);

        euler_basis(vehicle, vehicle->angle);
        rider->position = vu0_turn_point(*vehicle_rider_seat_offset_ptr.point, vehicle->basis, vehicle->position);
        rider->angle = *(vu0_q *)vehicle->angle;
        rider->moby->position = rider->position;
        *(vu0_q *)rider->moby->angle = *(vu0_q *)vehicle->angle;
        euler_basis(rider->moby, vehicle->angle);
        rider->fF0 = offset;
        turn_offset(&rider->fF0, &rider->fF0, rider->camera);
        rider->fF0 = vu0_add_xyz(rider->fF0, rider->position);
        rider->fE0 = rider->fF0;
    }
}
