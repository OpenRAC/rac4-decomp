/* cflags: -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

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
    Rider *rider;
} CameraVehicleSeat;
typedef struct {
    u8 pad0[0x170];
    CameraVehicleSeat *vehicle_seat;
    u8 pad174[0x280 - 0x174];
    vu0_q vehicle_offset;
    f32 f290[4];
} Camera;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern u8 D_00223220[];
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern vu0_q vector_turn_toward(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, void *, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, vu0_q *);

/* Turns a vehicle's camera towards the wanted angles, eases its offset, pulls it in front of a wall and shows it to the rider. */
void vehicle_gun_camera_apply(Moby *moby, Camera *camera, vu0_q from, vu0_q offset, vu0_q *wanted) {
    union { vu0_q q; f32 f[4]; } angles;
    vu0_q place;
    f32 *old = camera->f290;
    f32 step, part;
    Rider *rider;

    angles.q = *wanted;
    step = angle_sub_pal(angles.f[1], old[1]) * 0.05668197f * 1.5f;
    angles.f[1] = angle_add_pal(old[1], step);
    step = angle_sub_pal(angles.f[2], old[2]) * 0.05668197f * 1.5f;
    angles.f[2] = angle_add_pal(old[2], step);
    *(vu0_q *)camera->f290 = angles.q;
    place = vector_turn_toward(D_00223220, camera->vehicle_offset, offset, 0, 0.038388934f * 1.5f, 0.0f, 1);
    camera->vehicle_offset = place;
    from = vu0_add_z(from, vu0_const_x(0x3F000000));
    place = vu0_add_xyz(place, moby->position);
    part = collision_sweep_sphere(from, place, 0, moby, 0.1f);
    if (part < 1.0f) {
        place = vector_lerp(from, place, part);
        camera->vehicle_offset = vu0_sub_xyz(place, moby->position);
    }
    rider = camera->vehicle_seat->rider;
    if (rider && rider->f266D) {
        camera_scripted_set_position(rider->vt->index(rider), place);
        camera_scripted_set_angles(rider->vt->index(rider), &angles.q);
    }
}
