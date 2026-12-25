/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

typedef struct Owner {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[0x324 - 0x2B4];
    s32 *f324;
} Owner;

extern vu0_q D_004CEF40[];
vu0_q *D_002206D0 = D_004CEF40;
extern void func_L00_00695700(vu0_q *, f32);

/* Puts a moby at the owner's mount point, turned a quarter back against the owner's moby. */
void func_L00_006F5400(Owner *vehicle, Moby *moby) {
    vu0_q turn[3];
    vu0_q *m, *out;
    vu0_q x, y, z, a, b, c;
    s32 acc;
    Moby *vehicle_moby = vehicle->moby;

    moby->pos = vu0_turn_point(D_002206D0[*vehicle->f324], vehicle_moby->basis, vehicle_moby->pos);
    func_L00_00695700(turn, -1.5707964f);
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
