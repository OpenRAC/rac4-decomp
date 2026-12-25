/* Not matching yet: BYTES 132/996 (57 words differ) (tools/try_func.py func_L01_004ABD38 --diff). Not part of the build. */
/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct Vars {
    u8 pad000[0x4A0];
    f32 f4A0;
    f32 f4A4;
    u8 pad4A8[0x520 - 0x4A8];
    f32 f520;
    s32 f524;
    f32 f528;
    u8 pad52C[0x5A0 - 0x52C];
    f32 f5A0;
    f32 f5A4;
    u8 pad5A8[0x5C0 - 0x5A8];
    f32 angle[4];
    u8 pad5D0[0x5E0 - 0x5D0];
    vu0_q drift;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Moby;

f32 func_00453928(f32);
f32 func_00453B10(f32, f32);
f32 func_00488A58(void *);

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

static __inline__ vu0_q LZ(vu0_q v) { vu0_q r; __asm__("pextlw %0, $0, %1" : "=r"(r) : "r"(v)); return r; }
static __inline__ vu0_q HZ(vu0_q v) { vu0_q r; __asm__("pextuw %0, $0, %1" : "=r"(r) : "r"(v)); return r; }
static __inline__ vu0_q L(vu0_q hi, vu0_q lo) { return vu0_low_pair(hi, lo); }
static __inline__ vu0_q H(vu0_q hi, vu0_q lo) { return vu0_high_pair(hi, lo); }
static __inline__ void turn_over(vu0_q *out, const vu0_q *in) {
    vu0_q a = in[0], b = in[1], c = in[2];
    vu0_q cd, cd2, ab, ab2;
    cd = LZ(c);
    ab = L(b, a);
    ab2 = H(b, a);
    cd2 = HZ(c);
    out[0] = vu0_lower_pair(cd, ab);
    out[1] = vu0_upper_pair(cd, ab);
    out[2] = vu0_lower_pair(cd2, ab2);
}
static __inline__ f32 limit(f32 x, f32 size) {
    f32 low = -size;

    x = x > size ? size : x;
    return x < low ? low : x;
}

/* Lets an object drift: turns the direction by slowly running angles, moves the object and leans it by how far it is from its start. */
void func_L01_004ABD38(Moby *moby, vu0_q origin) {
    Vars *vars = moby->vars;

    if (func_00488A58(moby) == 0.0f) {
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->drift, vu0_float_x(vec_w(vars->drift))));
    } else {
        vu0_q basis[3];
        vu0_q drift;
        vu0_q xy, zw;
        f32 speed;

        vars->angle[0] = func_00453B10(vars->angle[0], 0.020071287f);
        vars->angle[1] = func_00453B10(vars->angle[1], 0.029961485f);
        vars->angle[2] = func_00453B10(vars->angle[2], 0.049741887f);
        vars->angle[3] = func_00453B10(vars->angle[2], 0.03490659f);
        euler_basis(basis, vars->angle);
        xy = vu0_xy_const(0x3FC00001, 0);
        zw = vu0_z_const(0);
        drift = vu0_turn_xyz(vu0_join(xy, zw), basis);
        speed = func_00453928(vars->angle[3]) * 0.5f + 0.5f;
        vars->drift = drift;
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(drift, vu0_float_x(speed)));
        vars->drift = vu0_set_w(vars->drift, vu0_w_float(speed));
        {
            vu0_q inverse[3];
            vu0_q offset;
            f32 x, y, f4A0, f4A4, f520, f528, f5A0, f5A4;

            inverse[0] = moby->basis[0]; inverse[1] = moby->basis[1]; inverse[2] = moby->basis[2]; turn_over(inverse, inverse);
            offset = vu0_turn_xyz(vu0_sub_xyz(moby->position, *(vu0_q *)&origin), inverse);
            y = vec_y(offset); x = vu0_read_x(offset);
            f5A0 = limit(y * -4.0f, 0.2617994f);
            f528 = limit(x * 5.0f, 0.5235988f);
            f4A0 = limit(y * -3.0f, 0.43633232f);
            f520 = limit(y * -3.0f, 0.2617994f);
            f4A4 = limit(x * 4.0f, 0.2617994f);
            f5A4 = limit(x * 4.0f, 0.5235988f);

            vars->f4A0 = f4A0;
            vars->f4A4 = f4A4;
            vars->f520 = f520;
            vars->f528 = f528;
            vars->f5A0 = f5A0;
            vars->f5A4 = f5A4;

        }
    }
}
