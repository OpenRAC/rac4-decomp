/* Not matching yet: BYTES 140/996 (tools/try_func.py func_L01_004ABD38 --diff). Not part of the build. */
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

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q low_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextlw %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ vu0_q high_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;
    __asm__("pextuw %0, %1, %2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}

static __inline__ vu0_q upper(vu0_q lo, vu0_q hi) {
    vu0_q r;
    __asm__("pcpyud %0, %1, %2" : "=r"(r) : "r"(lo), "r"(hi));
    return r;
}

static __inline__ vu0_q low_zero(vu0_q v) {
    vu0_q r;
    __asm__("pextlw %0, $0, %1" : "=r"(r) : "r"(v));
    return r;
}

static __inline__ vu0_q high_zero(vu0_q v) {
    vu0_q r;
    __asm__("pextuw %0, $0, %1" : "=r"(r) : "r"(v));
    return r;
}

static __inline__ void transpose(vu0_q *out, const Moby *moby) {
    vu0_q a = moby->basis[0];
    vu0_q c = moby->basis[2];
    vu0_q b = moby->basis[1];
    vu0_q ab, c0, ab2, c2;

    out[0] = a;
    out[1] = b;
    out[2] = c;
    c0 = low_zero(c);
    ab = low_pair(b, a);
    ab2 = high_pair(b, a);
    c2 = high_zero(c);
    out[0] = pcpyld_asm(c0, ab);
    out[1] = upper(ab, c0);
    out[2] = pcpyld_asm(c2, ab2);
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
        f32 speed;

        vars->angle[0] = func_00453B10(vars->angle[0], 0.020071287f);
        vars->angle[1] = func_00453B10(vars->angle[1], 0.029961485f);
        vars->angle[2] = func_00453B10(vars->angle[2], 0.049741887f);
        vars->angle[3] = func_00453B10(vars->angle[2], 0.03490659f);
        euler_basis(basis, vars->angle);
        drift = vu0_turn_xyz(join(vu0_xy_const(0x3FC00001, 0), vu0_z_const(0)), basis);
        speed = func_00453928(vars->angle[3]) * 0.5f + 0.5f;
        vars->drift = drift;
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(drift, vu0_float_x(speed)));
        vars->drift = vu0_set_w(vars->drift, vu0_w_float(speed));
        {
            vu0_q inverse[3];
            vu0_q offset;
            f32 x, y;

            transpose(inverse, moby);
            offset = vu0_turn_xyz(vu0_sub_xyz(moby->position, *(vu0_q *)&origin), inverse);
            y = vec_y(offset);
            x = vu0_read_x(offset);
            vars->f4A4 = limit(x * 4.0f, 0.2617994f);
            vars->f520 = limit(y * -3.0f, 0.2617994f);
            vars->f528 = limit(x * 5.0f, 0.5235988f);
            vars->f5A0 = limit(y * -4.0f, 0.2617994f);
            vars->f5A4 = limit(x * 4.0f, 0.5235988f);
            vars->f4A0 = limit(y * -3.0f, 0.43633232f);
        }
    }
}
