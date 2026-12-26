/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x144];
    Moby *rider;
} Vars;

struct Moby {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
};

typedef struct {
    vu0_q *axis;
} AxisRef;
extern vu0_q turret_seat_offset[];
AxisRef turret_seat_offset_ptr = { turret_seat_offset };

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* Brings an object's basis up to its angles and turns its rider the same way. */
void turret_update_rider_angle(Moby *moby) {
    Moby *rider = moby->vars->rider;
    s32 acc;

    if (rider != 0) {
        vu0_q angle = *(vu0_q *)moby->angle;

        euler_basis(moby, moby->angle);
        vu0_turn_acc(*turret_seat_offset_ptr.axis, moby->basis, acc);
        *(vu0_q *)rider->angle = angle;
    }
    /* FAKEMATCH: no instruction; the disc keeps the three ACC steps of the turn though nothing uses its result, so ACC was live
     * behind the turn. Without a reader flow deletes them, and as asms without an output they stop the scheduler. */
    __asm__("" : : "l"(acc));
}
