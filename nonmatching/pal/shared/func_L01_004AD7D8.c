/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 216/996 (85 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_004AD7D8 nonmatching/pal/shared/func_L01_004AD7D8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x4A0];
    f32 f4A0;
    f32 f4A4;
    u8 pad4A8[0x520 - 0x4A8];
    f32 f520;
    f32 f524;
    f32 f528;
    u8 pad52C[0x5A0 - 0x52C];
    f32 f5A0;
    f32 f5A4;
    u8 pad5A8[0x5C0 - 0x5A8];
    f32 angles[4];
    u8 pad5D0[0x10];
    vu0_q f5E0;
} State;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    State *state;
    u8 padB0[0x10];
    vu0_q rows[3];
} Moby;

extern f32 func_00489510(void *);
extern f32 func_00454328(f32, f32);
extern f32 func_00454140(f32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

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
}

static __inline__ f32 limit(f32 value, f32 most)
{
    return fmax_asm(fmin_asm(value, most), -most);
}

/* Lets the object sway around its place and leans its joints against the way it has moved. */
void func_L01_004AD7D8(Moby *moby, vu0_q old)
{
    State *state = moby->state;

    if (func_00489510(moby) == 0.0f) {
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(state->f5E0, vu0_float_x(vec_w(state->f5E0))));
    } else {
        vu0_q turn[3];
        vu0_q sway = vu0_w_axis();
        vu0_q xy;
        u64 zw;
        vu0_q before = old;
        f32 scale;

        state->angles[0] = func_00454328(state->angles[0], 0.024085544f);
        state->angles[1] = func_00454328(state->angles[1], 0.035953782f);
        state->angles[2] = func_00454328(state->angles[2], 0.059690267f);
        state->angles[3] = func_00454328(state->angles[2], 0.041887905f);
        euler_basis(turn, state->angles);
        xy = vu0_xy_const(0x3FE66667, 0);
        zw = vu0_zw_const(0);
        sway = vu0_turn_xyz_onto(sway, vu0_join(xy, zw), turn);
        scale = func_00454140(state->angles[3]) * 0.5f + 0.5f;
        state->f5E0 = sway;
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(sway, vu0_float_x(scale)));
        state->f5E0 = vu0_set_w(state->f5E0, vu0_w_float(scale));
        {
            vu0_q axes[3];
            vu0_q moved;
            f32 x;
            f32 y;
            f32 v4A0;
            f32 v4A4;
            f32 v520;
            f32 v528;
            f32 v5A0;
            f32 v5A4;

            axes[0] = moby->rows[0];
            axes[1] = moby->rows[1];
            axes[2] = moby->rows[2];
            vu0_transpose3(axes, axes);
            moved = vu0_turn_xyz(vu0_sub_xyz(moby->position, before), axes);
            x = vec_x(moved);
            y = vec_y(moved);
            v4A4 = limit(x * 4.0f, 0.2617994f);
            v520 = limit(y * -3.0f, 0.2617994f);
            v4A0 = limit(y * -3.0f, 0.43633232f);
            v528 = limit(x * 5.0f, 0.5235988f);
            v5A0 = limit(y * -4.0f, 0.2617994f);
            v5A4 = limit(x * 4.0f, 0.5235988f);
            state->f4A0 = v4A0;
            state->f4A4 = v4A4;
            state->f520 = v520;
            state->f528 = v528;
            state->f5A0 = v5A0;
            state->f5A4 = v5A4;
        }
    }
}
