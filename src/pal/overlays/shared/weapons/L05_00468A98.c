/* cflags: -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Rider Rider;
typedef struct {
    u8 pad0[0x4C];
    s32 (*index)(Rider *);
} RiderVt;
struct Rider {
    u8 pad0[0x14];
    RiderVt *vt;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
};
typedef struct {
    u8 pad0[0x2BC];
    Rider *f2BC;
} Seat;
typedef struct {
    u8 pad0[0x170];
    Seat *f170;
    u8 pad174[0x280 - 0x174];
    vu0_q f280;
    f32 f290[4];
} Camera;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Moby;

extern u8 D_00223220[];
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern vu0_q func_004FF558(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, void *, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_L01_00522BE0(s32, vu0_q);
extern void func_L01_00522C48(s32, vu0_q *);

/* Turns a vehicle's camera towards the wanted angles, eases its offset, pulls it in front of a wall and shows it to the rider. */
void func_L05_00468A98(Moby *moby, Camera *camera, vu0_q from, vu0_q offset, vu0_q *wanted) {
    union { vu0_q q; f32 f[4]; } angles;
    vu0_q place;
    f32 *old = camera->f290;
    f32 step, part;
    Rider *rider;

    angles.q = *wanted;
    step = func_00454370(angles.f[1], old[1]) * 0.05668197f * 1.5f;
    angles.f[1] = func_00454328(old[1], step);
    step = func_00454370(angles.f[2], old[2]) * 0.05668197f * 1.5f;
    angles.f[2] = func_00454328(old[2], step);
    *(vu0_q *)camera->f290 = angles.q;
    place = func_004FF558(D_00223220, camera->f280, offset, 0, 0.038388934f * 1.5f, 0.0f, 1);
    camera->f280 = place;
    from = vu0_add_z(from, vu0_const_x(0x3F000000));
    place = vu0_add_xyz(place, moby->f10);
    part = collision_sweep_sphere(from, place, 0, moby, 0.1f);
    if (part < 1.0f) {
        place = vector_lerp(from, place, part);
        camera->f280 = vu0_sub_xyz(place, moby->f10);
    }
    rider = camera->f170->f2BC;
    if (rider && rider->f266D) {
        func_L01_00522BE0(rider->vt->index(rider), place);
        func_L01_00522C48(rider->vt->index(rider), &angles.q);
    }
}
