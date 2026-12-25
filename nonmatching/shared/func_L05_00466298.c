/* Not matching yet: BYTES 27/2684 (19 words differ) (tools/try_func.py func_L05_00466298 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x1A0 - 0x110];
    s32 f1A0;
} Pad;

typedef struct {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x3BA - 0x2F4];
    s16 f3BA;
    u8 pad3BC[0x266D - 0x3BC];
    u8 f266D;
    u8 pad266E[0x2F00 - 0x266E];
    Pad *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
} Driver;

typedef struct {
    u8 pad0[0x250];
    vu0_q f250;
    u8 pad260[0x2B8 - 0x260];
    Driver *f2B8;
    u8 pad2BC[0x2D8 - 0x2BC];
    s32 f2D8;
    u8 pad2DC[4];
    u8 f2E0;
    u8 pad2E1[0x2F0 - 0x2E1];
    f32 f2F0;
} Ship;

typedef struct {
    u8 pad0[0x170];
    Ship *f170;
    f32 f174;
    u8 pad178[0x1D6 - 0x178];
    u8 f1D6;
    u8 pad1D7[0x1FC - 0x1D7];
    f32 f1FC;
    u8 pad200[8];
    f32 f208;
    u8 pad20C[4];
    f32 f210;
    u8 pad214[0x22C - 0x214];
    f32 f22C;
    u8 pad230[0x2A0 - 0x230];
    vu0_q f2A0;
    f32 f2B0[2];
    f32 f2B8;
    u8 pad2BC[4];
    f32 f2C0[2];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    f32 fF0[4];
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    u8 pad1C[4];
    vu0_q f20;
} Hit;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[0x20];
} Options;

s32 D_002217C8 = 0;
s32 D_002217CC = 1;
extern s32 D_002229BC;
extern s32 D_002229C4;
extern s32 D_002229C8;
extern s32 D_0021E694;
extern Options D_00171D38;
extern s32 D_00171E00[][10];
extern s32 D_00171E78[][10];
extern Hit D_0023F280;
extern f32 func_00453B10(f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern f32 func_00475D98(f32, f32 *, f32 *, f32, f32, f32, s32);
extern vu0_q func_004FE080(vu0_q, f32);
extern s32 func_L05_004658B8(Object *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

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

static __inline__ vu0_q scale_x(vu0_q v, vu0_q x) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q scale_y(vu0_q v, vu0_q x) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q low_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;

    __asm__("pextlw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
    return r;
}

static __inline__ vu0_q high_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;

    __asm__("pextuw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi));
    return r;
}

static __inline__ vu0_q lower_pair(vu0_q hi, vu0_q lo) {
    vu0_q r;

    __asm__("pcpyld %0, %2, %1" : "=r"(r) : "r"(lo), "r"(hi));
    return r;
}

static __inline__ void transpose(vu0_q *out, const vu0_q *in) {
    vu0_q a = in[0], b = in[1], c = in[2], d = in[3];
    vu0_q ab, cd, ab2, cd2;

    cd = low_pair(d, c);
    ab = low_pair(b, a);
    cd2 = high_pair(d, c);
    ab2 = high_pair(b, a);
    out[0] = lower_pair(cd, ab);
    out[1] = vu0_upper_pair(cd, ab);
    out[2] = lower_pair(cd2, ab2);
    out[3] = vu0_upper_pair(cd2, ab2);
}

/* The turn that undoes a set of axes. */
static __inline__ void inverse_of(vu0_q *m, const vu0_q *axes) {
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    m[3] = vu0_axis_w();
    transpose(m, m);
}

static __inline__ f32 kept_x(vu0_q v) {
    vu0_q slot[1];

    slot[0] = v;
    return vu0_read_x(slot[0]);
}

#define turn_acc(v, m, acc) \
    __extension__({ \
        vu0_q r_, v_ = (v); \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v_)); \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v_)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"((m)[2]), "j"(v_)); \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_)); \
        r_; \
    })

#define dot_acc(a, b, acc) kept_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A speed by its own factor for each direction. */
#define SCALE_BY(x, up, down) \
    if ((x) > 0.0f) { \
        (x) *= (up); \
    } else { \
        (x) *= (down); \
    }

/* Steers a hovering ship by its driver's sticks and buttons: thrust, turn and tilt; returns whether it hit something. */
s32 func_L05_00466298(Object *o) {
    vu0_q inverse[4];
    Vec local;
    vu0_q axes[3];
    vu0_q accel;
    struct { vu0_q q; } speed;
    Vars *vars = o->fAC;
    Pad *pad = 0;
    f32 limit = 40.0f;
    f32 ahead, side, turn, lift, flip, fwd, t;
    vu0_q now, before, thrust;
    s32 acc;
    s32 moved, index, mode;

    if (D_002229BC != 0) {
        if (D_002217C8 != 0) {
            D_002229C8 = 2;
        } else if (D_002217CC != 0) {
            D_002229C4 = 2;
            D_002229C8 = 2;
        } else {
            D_002229C8 = 0;
        }
    }
    if (vars->f170 != 0 && vars->f170->f2B8 != 0) {
        if (vars->f170->f2B8->f266D != 0) {
            vars->f170->f2D8 |= 0x800;
        }
        if (vars->f170->f2B8->f3BA == 0) {
            pad = vars->f170->f2B8->f2F00;
        }
    }
    turn = 0.0f;
    inverse_of(inverse, o->fC0);
    local.q = vu0_turn4(vars->f2A0, inverse);
    __asm__("qmfc2 %0, %1" : "=r"(before) : "j"(local.q));
    vars->f2B8 *= 0.9f;
    index = vars->f170->f2B8->f2F10;
    mode = D_00171D38.fA8[index];
    side = pad != 0 ? -pad->f108 : 0.0f;
    flip = D_00171E00[mode][index] != 0 ? 1.0f : -1.0f;
    {
        f32 sign = D_00171E78[mode][index] != 0 ? -1.0f : 1.0f;

        vars->f170->f2B8->f2F0 = 0;
        if (mode == 0) {
            sign = 1.0f;
        }
        turn = pad != 0 ? -pad->f100 * sign : 0.0f;
    }
    ahead = pad != 0 ? -pad->f10C : 0.0f;
    if (vars->f1FC < ahead) {
        vars->f1FC = MIN(vars->f1FC + 0.1f, ahead);
    } else if (vars->f1FC > ahead) {
        vars->f1FC = MAX(vars->f1FC - 0.075f, ahead);
    }
    lift = 0.0f;
    if (pad != 0) {
        if (pad->f1A0 & 0x82) {
            lift = 1.0f;
        }
        if (pad->f1A0 & 0x41) {
            lift -= 1.0f;
        }
        lift = MIN(lift, 1.0f);
        lift = MAX(lift, -1.0f);
    }
    side *= 0.011111111f;
    turn *= 0.0020362176f;
    SCALE_BY(ahead, 0.013888889f, 0.008333334f)
    SCALE_BY(lift, 0.011111111f, 0.011111111f)
    vars->f2B8 = func_00453B10(vars->f2B8, turn);
    vars->f2B8 = MIN(vars->f2B8, 0.17453294f);
    vars->f2B8 = MAX(vars->f2B8, -0.17453294f);
    o->fF0[2] = func_00453B10(o->fF0[2], vars->f2B8);
    thrust = vu0_join(vu0_xy_mixed(ahead, side), vu0_z_const(0));
    local.q = 0;
    local.f[2] = o->fF0[2];
    local.f[1] = vars->f174;
    euler_basis(axes, local.f);
    accel = turn_acc(thrust, axes, acc);
    accel = vu0_add_z(accel, vu0_float_x(lift));
    speed.q = vu0_set_x(speed.q, vu0_float_x(dot_acc(axes[0], vars->f2A0, acc)));
    speed.q = vu0_set_y(speed.q, vu0_float_x(dot_acc(axes[1], vars->f2A0, acc)));
    speed.q = vu0_set_z(speed.q, vu0_float_x(dot_acc(axes[2], vars->f2A0, acc)));
    speed.q = scale_x(speed.q, vu0_const_x(0x3F7AE148));
    speed.q = scale_y(speed.q, vu0_const_x(0x3F733333));
    speed.q = vu0_scale_z(speed.q, vu0_const_x(0x3F733333));
    vars->f2A0 = vu0_turn_point(speed.q, axes, accel);
    if (dot(vars->f2A0, vars->f2A0) > 0.0f) {
        fwd = dot(unit_of(vars->f2A0), axes[0]);
    } else {
        fwd = 0.0f;
    }
    if (D_0021E694 == 1) {
        if (fwd < 0.0f) {
            t = func_004756D0(12.0f, 24.0f, -fwd);
        } else {
            t = func_004756D0(12.0f, 30.0f, fwd);
        }
    } else {
        if (fwd < 0.0f) {
            t = func_004756D0(14.0f, 24.0f, -fwd);
        } else {
            t = func_004756D0(14.0f, 30.0f, fwd);
        }
    }
    vars->f2A0 = func_004FE080(vars->f2A0, t * 0.016666668f);
    vars->f170->f2F0 = length(vars->f2A0);
    vars->f170->f250 = vars->f2A0;
    moved = func_L05_004658B8(o);
    local.q = vu0_sum_lo_xyz(vu0_mul(vars->f2A0, axes[0]), vu0_ones());
    fwd = vu0_read_x(local.q) * 2.0f;
    fwd = MIN(fwd, 1.0f);
    fwd = MAX(fwd, -1.0f);
    fwd = func_004756D0(0.5f, 1.0f, fwd);
    turn = -((vars->f208 - vars->f210) * fwd);
    turn = MIN(turn, 0.7f);
    turn = MAX(turn, -0.7f);
    func_00475D98(turn, &vars->f2C0[0], &vars->f2B0[0], 0.007f, 0.2f, 0.020362176f, 0);
    o->fF0[0] = vars->f2C0[0];
    if (pad != 0) {
        f32 pull = pad->f104 * -0.012f;

        vars->f174 += pull * flip;
    }
    vars->f174 = MIN(vars->f174, limit * 0.017453292f);
    vars->f174 = MAX(vars->f174, -limit * 0.017453292f);
    o->fF0[1] = vars->f174;
    local.q = vu0_turn4(vars->f2A0, inverse);
    turn = vec_x(before);
    turn = (vu0_read_x(local.q) - turn) * 45.0f;
    ahead = 0.008f;
    if (fabs_asm(turn) <= 0.001f) {
        ahead = 0.00080000004f;
    }
    func_00475D98(turn, &vars->f2C0[1], &vars->f2B0[1], ahead, 0.2f, 0.029088823f, 0);
    vars->f2C0[1] = MIN(vars->f2C0[1], 0.55f);
    vars->f2C0[1] = MAX(vars->f2C0[1], -0.5f);
    o->fF0[1] = func_00453B10(o->fF0[1], vars->f2C0[1]);
    {
    struct { vu0_q q; } start, end;

    start.q = o->f10;
    end.q = vu0_sub_xyz(start.q, vu0_pack(vu0_xy_zero(), vu0_zw_const(0x40A00000)));
    vars->f170->f2E0 = 1;
    if (func_00441088(&start.q, &end.q, 2, o, 0)) {
        vu0_q *hit = &D_0023F280.f20;

        vars->f22C = vu0_lane_z(*hit);
        if (vars->f1D6 != 0 || (((Object **)hit)[-2] != 0 && ((Object **)hit)[-2]->fBC == 0x1981)) {
            vars->f170->f2E0 = 0;
        }
    }
    }
    return moved;
}
