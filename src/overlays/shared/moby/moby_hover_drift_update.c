/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct HoverDriftVars {
    u8 pad000[0x4A0];
    f32 first_lean_pitch;
    f32 first_lean_roll;
    u8 pad4A8[0x520 - 0x4A8];
    f32 second_lean_pitch;
    s32 f524;
    f32 second_lean_roll;
    u8 pad52C[0x5A0 - 0x52C];
    f32 third_lean_pitch;
    f32 third_lean_roll;
    u8 pad5A8[0x5C0 - 0x5A8];
    f32 angle[4];
    u8 pad5D0[0x5E0 - 0x5D0];
    vu0_q drift;
} HoverDriftVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    HoverDriftVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Moby;

f32 math_cos(f32);
f32 angle_add(f32, f32);
f32 moby_get_time_scale(void *);

/* Builds a vector from x, y and z. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Builds the three rows of the rotation by the given angles. */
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

/* The smaller of two numbers. */
static __inline__ f32 smaller(f32 a, f32 b) { return a > b ? b : a; }

/* The larger of two numbers. */
static __inline__ f32 larger(f32 a, f32 b) { return a < b ? b : a; }

/* Lets an object drift: turns the direction by slowly running angles, moves the object and leans it by how far it is from its start. */
void moby_hover_drift_update(Moby *moby, vu0_q origin) {
    HoverDriftVars *vars = moby->vars;

    if (moby_get_time_scale(moby) == 0.0f) {
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->drift, vu0_float_x(vec_w(vars->drift))));
    } else {
        vu0_q basis[3];
        vu0_q drift;
        vu0_q xy, zw;
        f32 speed;

        vars->angle[0] = angle_add(vars->angle[0], 0.020071287f);
        vars->angle[1] = angle_add(vars->angle[1], 0.029961485f);
        vars->angle[2] = angle_add(vars->angle[2], 0.049741887f);
        vars->angle[3] = angle_add(vars->angle[2], 0.03490659f);
        euler_basis(basis, vars->angle);
        xy = vu0_xy_const(0x3FC00001, 0);
        zw = vu0_z_const(0);
        drift = vu0_turn_xyz(vu0_join(xy, zw), basis);
        speed = math_cos(vars->angle[3]) * 0.5f + 0.5f;
        vars->drift = drift;
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(drift, vu0_float_x(speed)));
        vars->drift = vu0_set_w(vars->drift, vu0_w_float(speed));
        {
            vu0_q inverse[3];
            vu0_q a, b, c, ab, cd, ab2, cd2, first, away, offset;
            f32 y, f4A0, f4A4, f520, f528, f5A0, f5A4;

            /* The object's axes, turned in place: rows into columns, with 0 as the fourth row. */
            a = moby->basis[0];
            c = moby->basis[2];
            b = moby->basis[1];
            inverse[0] = a;
            inverse[1] = b;
            inverse[2] = c;
            ab = vu0_low_pair(b, a);
            cd = vu0_low_pair(0, c);
            first = vu0_lower_pair(cd, ab);
            cd = vu0_upper_pair(cd, ab);
            ab2 = vu0_high_pair(b, a);
            away = vu0_sub_xyz(moby->position, *(vu0_q *)&origin);
            /* FAKEMATCH: two redundant stores. They are instructions for the first scheduler and lengthen the lives of
             * the rows, which local-alloc ranks by references / life; no code is left of them. */
            inverse[1] = b;
            inverse[2] = c;
            cd2 = vu0_high_pair(0, c);
            ab2 = vu0_lower_pair(cd2, ab2);
            inverse[0] = first;
            inverse[1] = cd;
            inverse[2] = ab2;
            /* The way from the start in the object's own axes. */
            offset = vu0_turn_xyz(away, inverse);
            /* FAKEMATCH: a redundant store for the same reason; reload_cse_regs drops it. */
            inverse[0] = first;
            y = vec_y(offset);

            f4A0 = smaller(y * -3.0f, 0.43633232f);
            f4A4 = smaller(vec_x(offset) * 4.0f, 0.2617994f);
            f528 = smaller(vec_x(offset) * 5.0f, 0.5235988f);
            f5A0 = smaller(y * -4.0f, 0.2617994f);
            f520 = smaller(y * -3.0f, 0.2617994f);
            f5A4 = smaller(vec_x(offset) * 4.0f, 0.5235988f);
            f4A0 = larger(f4A0, -0.43633232f);
            f4A4 = larger(f4A4, -0.2617994f);
            f520 = larger(f520, -0.2617994f);
            f528 = larger(f528, -0.5235988f);
            f5A0 = larger(f5A0, -0.2617994f);
            f5A4 = larger(f5A4, -0.5235988f);
            vars->first_lean_pitch = f4A0;
            vars->first_lean_roll = f4A4;
            vars->second_lean_pitch = f520;
            vars->second_lean_roll = f528;
            vars->third_lean_pitch = f5A0;
            vars->third_lean_roll = f5A4;
            /* FAKEMATCH: no instruction. On the disc no result takes the register of y * -3, so the product lives on
             * behind both its min.s; without a late reader local-alloc ties f520 to it. The first turned row is read
             * here too, which ranks it under cd2 ($t1 and $t0). */
            __asm__("" : : "f"(y * -3.0f), "r"(first));
        }
    }
}
