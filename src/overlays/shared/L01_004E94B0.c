/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q center;
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x2BC];
    s32 taken;
} Seat;

typedef struct {
    u8 pad0[0x2E0];
    Seat *seat;
    u8 pad2E4[0x40];
    f32 pitch;
    f32 turn;
} Vars;

typedef struct {
    f32 v[3];
} Angles;

extern vu0_q D_003AB880[3];
extern vu0_q D_003AB8B0[3];
vu0_q *D_00222484 = D_003AB880;
vu0_q *D_00222488 = D_003AB8B0;
f32 D_00222490[3] = {0.2617994f, 0.17453292f, 0.08726646f};
f32 D_002224A0[3] = {0.20943952f, 0.034906585f, 0.17453292f};

extern s32 func_L00_006A9E60(void);
extern f32 func_004756D0(f32, f32, f32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern f32 func_00453B10(f32, f32);
extern void func_L01_004E8580(Moby *, Vars *, vu0_q, vu0_q, f32 *, s32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Three rows from three angles. */
static __inline__ void euler_rows(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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
}

/* Moves the camera of a taken seat to its place for the angle at which it looks up or down. */
void func_L01_004E94B0(Moby *moby, Vars *vars) {
    f32 angles[3];
    vu0_q m[4];
    vu0_q offset;
    vu0_q back;
    f32 raise;
    f32 part;
    s32 acc;
    u32 rows_at;
    const vu0_q *rows;

    if (vars->seat->taken == 0) {
        return;
    }
    if (vars->turn < 0.0f) {
        part = vars->turn / -0.52359879f;
        if (func_L00_006A9E60()) {
            raise = func_004756D0(D_002224A0[1], D_002224A0[0], part);
        } else {
            raise = func_004756D0(D_00222490[1], D_00222490[0], part);
        }
        back = func_004756E0(D_00222488[1], D_00222488[0], part);
        offset = func_004756E0(D_00222484[1], D_00222484[0], part);
    } else {
        part = vars->turn / 0.52359879f;
        if (func_L00_006A9E60()) {
            raise = func_004756D0(D_002224A0[1], D_002224A0[2], part);
        } else {
            raise = func_004756D0(D_00222490[1], D_00222490[2], part);
        }
        back = func_004756E0(D_00222488[1], D_00222488[2], part);
        offset = func_004756E0(D_00222484[1], D_00222484[2], part);
    }
    angles[0] = 0.0f;
    angles[1] = func_00453B10(vars->turn, raise);
    angles[2] = vars->pitch;
    euler_rows(m, angles);
    {
        vu0_q placed[1];

        rows_at = (u32)moby->basis;
        rows = (const vu0_q *)rows_at;
        vu0_store_unit(&m[3]);
        m[3] = vu0_turn_acc(offset, rows, acc);
        m[3] = vu0_set_w(m[3], vu0_w_bits(0x3F800000));
        placed[0] = vu0_turn4_row(back, m[0], m[1], m[2], m[3], acc);
        func_L01_004E8580(moby, vars, vu0_add_xyz(moby->position, m[3]), placed[0], angles, 0);
    }
}
