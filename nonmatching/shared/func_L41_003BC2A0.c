/* Not matching yet: SIZE ours 2648 / disc 2656 (tools/try_func.py func_L41_003BC2A0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "vu0.h"
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) { return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)); }
#define ADD_ vu0_add_xyz
#define SUB_ vu0_sub_xyz
typedef struct Pulse {
    u8 pad0[8];
    f32 size;
    f32 phase;
} Pulse;

typedef struct Spark {
    u8 pad0[0x20];
    Pulse pulse;
} Spark;

typedef struct Vars {
    f32 pulse;
    f32 phase;
    s16 f8;
    f32 fC;
    vu0_q position;
    vu0_q direction;
    Spark *sparks[8];
    u8 pad50[2];
    u8 f52;
    s16 f54[4];
    u8 pad5C[4];
    f32 f60[4];
    s32 f70;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    union {
        vu0_q q;
        f32 f[4];
    } angle;
} Moby;

extern struct { Moby *p; } D_00223588;
extern s32 D_00223450;
extern vu0_q D_00372CB0[];
extern vu0_q D_00372D30[];
extern const f32 D_0038DC98[];
extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472630(f32, f32);
extern vu0_q func_0047ADF0(vu0_q, vu0_q, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern s32 func_L41_003BB8D8(Moby *, u8 *);
extern void func_L41_003BBA98(void);
extern void func_L41_003BBC28(Moby *);

/* The three axes of a turn by three angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = make_row(cy * cz, cy * sz, -sy);
    moby->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    moby->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* A vector scaled to a length. */
static __inline__ vu0_q scaled(vu0_q v, f32 length, s32 *acc) {
    vu0_q r, product, scale, sum;
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    s32 bits, q, word;

    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    r = v;
    
    product = vu0_square(r);
    
    __asm__("vadday.x ACC, %1, %1y" : "=l"(*acc) : "j"(product));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(*acc));
    
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v) );
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* A vector scaled to a length. */
static __inline__ void set_length(vu0_q *out, vu0_q v, f32 length, s32 *acc) {
    *out = scaled(v, length, acc);
}

/* A vector scaled to a length. */
static __inline__ void set_size(vu0_q *out, vu0_q v, f32 length, s32 *acc) {
    *out = vu0_resize_at(&v, length);
}

static __inline__ void first_length(vu0_q *out, vu0_q v, f32 length, s32 *acc) {
    *out = vu0_resize_at(&v, length);
}
static __inline__ void second_length(vu0_q *out, vu0_q v, f32 length, s32 *acc) {
    *out = vu0_resize_copy(v, length);
}

/* One vector into another. */
static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* The cross product of two vectors. */
static __inline__ void set_cross(vu0_q *out, vu0_q a, const vu0_q *in, s32 *acc) {
    vu0_q b = *in;
    *out = vu0_cross_acc(b, a, b, *acc);
}

/* Sets the flag of a state the first time it runs; 1 if it was not set. */
static __inline__ s32 first_run(Moby *moby) {
    s32 first = (moby->fBE ^ 1) & 1;

    if (first) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Updates a glow that follows its parent and wears eight sparks: 0 sets it up (the first one makes the shared
 * directions and axes), 1 and 2 follow the parent and pulse the sparks, 3 ends it, 4 waits. */
void func_L41_003BC2A0(Moby *moby) {
    Vars *vars = moby->vars;
    f32 zero, yaw, spin;
    vu0_q up;
    s32 i, j, k;
    s32 acc;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->flags |= 0x41;
        moby->f98 = 0;
        moby->f67 = 0;
        moby->position = moby->parent->position;
        moby->angle.q = moby->parent->angle.q;
        euler_basis(moby, moby->angle.f);
        vars->position = vu0_resize_at(&moby->basis[2], 0.5f);
        vars->position = vu0_add_xyz(vars->position, moby->position);
        *(s32 *)&vars->pulse = 0;
        vars->f8 = 0;
        zero = vars->pulse;
        vars->phase = func_004725D8(zero, 3.1415927f);
        vars->fC = zero;
        vars->f52 = 0;
        for (i = 0; i < 4; i++) {
            vars->f60[i] = func_00472560(0xFF);
            vars->f54[i] = 90;
        }
        for (j = 7; j >= 0; j--) {
            vars->sparks[j] = 0;
        }
        if (D_00223588.p == 0) {
            vu0_q x, y, z;
            vu0_q *basis;
            euler_basis(moby, moby->angle.f);
            D_00223588.p = moby;
            moby->f30 = 0xFF;
            basis = moby->basis;
            x = moby->basis[0];
            y = basis[1];
            z = basis[2];
            set_size(&D_00372CB0[0], x, 0.25f, &acc);
            copy(&D_00372D30[0], z);
            set_size(&D_00372CB0[1], y, 0.25f, &acc);
            copy(&D_00372D30[1], x);
            set_size(&D_00372CB0[2], z, 0.25f, &acc);
            copy(&D_00372D30[2], y);
            set_length(&D_00372CB0[3], vu0_add_xyz(x, z), 0.25f, &acc);
            set_cross(&D_00372D30[3], y, &D_00372CB0[3], &acc);
            set_length(&D_00372CB0[4], vu0_add_xyz(x, y), 0.25f, &acc);
            set_cross(&D_00372D30[4], z, &D_00372CB0[4], &acc);
            set_length(&D_00372CB0[5], vu0_sub_xyz(y, z), 0.25f, &acc);
            set_cross(&D_00372D30[5], x, &D_00372CB0[5], &acc);
            set_length(&D_00372CB0[6], vu0_sub_xyz(x, z), 0.25f, &acc);
            set_cross(&D_00372D30[6], y, &D_00372CB0[6], &acc);
            set_length(&D_00372CB0[7], vu0_sub_xyz(x, y), 0.25f, &acc);
            set_cross(&D_00372D30[7], z, &D_00372CB0[7], &acc);
        }
        yaw = func_004725D8(0.0f, 6.2831855f);
        vars->direction = func_004FE850(&D_00223450, 1.0f, yaw, func_004725D8(-1.5707964f, 1.5707964f));
        spin = func_00472630(0.785398f, 1.5707964f);
        vars->direction = vu0_set_w(vars->direction, vu0_w_float(spin));
    case 1:
        moby->position = moby->parent->position;
        vars->position = moby->parent->position;
        vars->position = func_0047ADF0(moby->position, vars->position, -0.5f);
        moby->state = 2;
    case 2:
        vars->position = moby->position;
        up = vu0_resize_acc(moby->basis[2], 0.5f, acc);
        vars->position = vu0_add_xyz(vars->position, up);
        for (k = 0; k < 8; k++) {
            Spark *spark = vars->sparks[k];
            if (spark != 0) {
                Pulse *pulse = &spark->pulse;
                pulse->size = func_00453940(pulse->phase) * 0.15f + 0.25f;
                pulse->phase = func_00453B10(pulse->phase, D_0038DC98[k]);
            }
        }
        vars->pulse = func_00453940(vars->phase) * 0.06f;
        vars->phase = func_00453B10(vars->phase, 0.034906585f);
        if (D_00223588.p == moby) {
            func_L41_003BBA98();
        }
        func_L41_003BB8D8(moby, 0);
        break;
    case 3:
        if (first_run(moby)) {
            vars->f70 = 0;
        }
        func_L41_003BBC28(moby);
        break;
    case 4:
        if (D_00223588.p == moby) {
            func_L41_003BBA98();
        }
        break;
    }
}
