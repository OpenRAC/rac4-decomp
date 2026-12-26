/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x2BC];
    void *rider;
} CameraVehicleSeat;
typedef struct {
    u8 pad0[0x170];
    CameraVehicleSeat *vehicle_seat;
    u8 pad174[0x270 - 0x174];
    f32 vehicle_yaw;
    f32 vehicle_pitch;
} Camera;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

extern vu0_q vehicle_gun_camera_offsets[];
extern vu0_q hover_ship_gunner_offsets[];
vu0_q *hover_ship_gunner_pivots_ptr = vehicle_gun_camera_offsets;
vu0_q *hover_ship_gunner_offsets_ptr = hover_ship_gunner_offsets;
extern f32 hover_ship_gunner_tilt_min_pitch;
extern f32 hover_ship_gunner_tilt_level;
extern f32 hover_ship_gunner_tilt_max_pitch;
extern f32 angle_add(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 vehicle_gun_camera_pivot_height(Moby *);
extern void vehicle_gun_camera_apply(Moby *, Camera *, vu0_q, vu0_q, f32 *);

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
    vu0_store_unit(&m[3]);
}

/* Puts a matrix at the point its pivot has in the axes of an object, and turns an offset by it. */
static __inline__ vu0_q turn_about(vu0_q *m, u32 axes, vu0_q pivot, vu0_q offset) {
    vu0_q saved[1];
    s32 acc;

    m[3] = vu0_turn_acc(pivot, (vu0_q *)axes, acc);
    m[3] = vu0_set_w(m[3], vu0_w_const(0x3F80));
    saved[0] = vu0_turn4_row(offset, m[0], m[1], m[2], m[3], acc);
    return saved[0];
}

/* Works out where the camera of a vehicle wants to be from its pitch: blends the tilt, the offset and the point it turns
 * about, turns them by the vehicle and by the camera's angles, and hands them on. */
void vehicle_gun_camera_update(Moby *moby, Camera *camera) {
    f32 angle[4];
    vu0_q m[4];
    vu0_q offset, place, wanted, pivot;
    f32 tilt, part;

    if (camera->vehicle_seat->rider) {
        if (camera->vehicle_pitch < 0.0f) {
            part = camera->vehicle_pitch / -0.5235988f;
            tilt = lerp_float(hover_ship_gunner_tilt_level, hover_ship_gunner_tilt_min_pitch, part);
            offset = vector_lerp(hover_ship_gunner_offsets_ptr[1], hover_ship_gunner_offsets_ptr[0], part);
            pivot = vector_lerp(hover_ship_gunner_pivots_ptr[1], hover_ship_gunner_pivots_ptr[0], part);
        } else {
            part = camera->vehicle_pitch / 1.0471976f;
            tilt = lerp_float(hover_ship_gunner_tilt_level, hover_ship_gunner_tilt_max_pitch, part);
            offset = vector_lerp(hover_ship_gunner_offsets_ptr[1], hover_ship_gunner_offsets_ptr[2], part);
            pivot = vector_lerp(hover_ship_gunner_pivots_ptr[1], hover_ship_gunner_pivots_ptr[2], part);
        }
        angle[0] = 0.0f;
        angle[1] = angle_add(camera->vehicle_pitch, tilt * 0.017453292f);
        angle[2] = camera->vehicle_yaw;
        euler_basis(m, angle);
        wanted = turn_about(m, (u32)moby->basis, pivot, offset);
        place = moby->position;
        place = vu0_set_z(place, vu0_float_x(vehicle_gun_camera_pivot_height(moby)));
        place = vu0_add_xyz(place, m[3]);
        vehicle_gun_camera_apply(moby, camera, place, wanted, angle);
    }
}
