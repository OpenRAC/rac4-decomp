/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[0x324 - 0x2B4];
    s32 *vehicle_class;
} Vehicle;

extern vu0_q vehicle_mount_offset_table[];
vu0_q *vehicle_mount_offsets = vehicle_mount_offset_table;
extern void matrix_make_rotation_y(vu0_q *, f32);

/* Puts a moby at the owner's mount point, turned a quarter back against the owner's moby. */
void vehicle_place_mounted_moby(Vehicle *vehicle, Moby *moby) {
    vu0_q turn[3];
    vu0_q *m, *out;
    vu0_q x, y, z, a, b, c;
    s32 acc;
    Moby *vehicle_moby = vehicle->moby;

    moby->pos = vu0_turn_point(vehicle_mount_offsets[*vehicle->vehicle_class], vehicle_moby->basis, vehicle_moby->pos);
    matrix_make_rotation_y(turn, -1.5707964f);
    m = vehicle_moby->basis;
    out = moby->basis;
    x = m[0];
    y = m[1];
    z = m[2];
    a = turn[0];
    b = turn[1];
    c = turn[2];
    out[0] = vu0_turn_row(a, x, y, z, acc);
    out[1] = vu0_turn_row(b, x, y, z, acc);
    out[2] = vu0_turn_row(c, x, y, z, acc);
}
