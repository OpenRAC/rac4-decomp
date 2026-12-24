/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x2BC];
    void *f2BC;
} Seat;
typedef struct {
    u8 pad0[0x170];
    Seat *f170;
    u8 pad174[0x270 - 0x174];
    f32 f270;
    f32 f274;
} Camera;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xC0 - 0x20];
    vu0_q fC0[3];
} Moby;

extern vu0_q D_003A2C40[];
extern vu0_q D_003A2C70[];
vu0_q *D_00221794 = D_003A2C40;
vu0_q *D_00221798 = D_003A2C70;
extern f32 D_002217A0;
extern f32 D_002217A4;
extern f32 D_002217A8;
extern f32 func_00453B10(f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern f32 func_L05_00467320(Moby *);
extern void func_L05_00467870(Moby *, Camera *, vu0_q, vu0_q, f32 *);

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
void func_L05_00467A38(Moby *moby, Camera *camera) {
    f32 angle[4];
    vu0_q m[4];
    vu0_q offset, place, wanted, pivot;
    f32 tilt, part;

    if (camera->f170->f2BC) {
        if (camera->f274 < 0.0f) {
            part = camera->f274 / -0.5235988f;
            tilt = func_004756D0(D_002217A4, D_002217A0, part);
            offset = func_004756E0(D_00221798[1], D_00221798[0], part);
            pivot = func_004756E0(D_00221794[1], D_00221794[0], part);
        } else {
            part = camera->f274 / 1.0471976f;
            tilt = func_004756D0(D_002217A4, D_002217A8, part);
            offset = func_004756E0(D_00221798[1], D_00221798[2], part);
            pivot = func_004756E0(D_00221794[1], D_00221794[2], part);
        }
        angle[0] = 0.0f;
        angle[1] = func_00453B10(camera->f274, tilt * 0.017453292f);
        angle[2] = camera->f270;
        euler_basis(m, angle);
        wanted = turn_about(m, (u32)moby->fC0, pivot, offset);
        place = moby->f10;
        place = vu0_set_z(place, vu0_float_x(func_L05_00467320(moby)));
        place = vu0_add_xyz(place, m[3]);
        func_L05_00467870(moby, camera, place, wanted, angle);
    }
}
