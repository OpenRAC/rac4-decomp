/* Not matching yet: BYTES 239/2492 (103 words differ) (tools/try_func.py func_004259F0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;

typedef struct {
    s32 joint[2];
} Joints;

typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x20 - 8];
    f32 f20;
    u8 pad24[0x2C - 0x24];
    f32 f2C;
} Flame;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Flame *vars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q fA0;
    u8 padB0[0x270 - 0xB0];
    vu0_q f270;
    u8 pad280[0x19B0 - 0x280];
    f32 f19B0;
    u8 pad19B4[0x23E0 - 0x19B4];
    Moby *f23E0;
} Player;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    f32 x, y, z;
} Vertex;

extern u64 func_00448F98(s32, s32);
extern void func_0044AD28(void);
extern void func_0044CC28(s32, void *, void *, void *, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern void func_0044DE80(void *, s32, u64, s32);
extern f32 func_00453B10(f32, f32);
extern void func_0046CA10(Moby *, s32, Joints *, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern s32 func_00525190(Player *);
extern Player *D_0021EDB8;
extern vu0_q D_003CD7C0[], D_003CED30[], D_003CED70[];

vu0_q *D_0021E6D0 = D_003CD7C0;
vu0_q *D_0021E6D4 = D_003CED30;
vu0_q *D_0021E6D8 = D_003CED70;
f32 D_0021E6DC = 0.25f;
f32 D_0021E6E0 = 0.25f;
f32 D_0021E6E4 = 0.25f;
f32 D_0021E6E8 = 0.11f;
extern Joints D_0021E6F0[];
extern Joints D_0021E6F8[];
extern s32 D_00221270[2];
extern Vertex D_002224A0[];
extern vu0_q D_00229BC0[];
extern f32 D_003CE400[][2];
extern u32 D_003CEA20[];
extern f32 D_003CEDB0[][2];

static __inline__ vu0_q unit_w(void) {
    vu0_q v;
    __asm__("vmove.xyzw %0, $vf0" : "=j"(v));
    return v;
}

/* The axes and the origin of a new coordinate system. */
static __inline__ void unit_matrix(vu0_q *matrix) {
    vu0_q w = unit_w();
    vu0_q z = vu0_rotate_lanes(w);
    vu0_q y = vu0_rotate_lanes(z);
    vu0_q x = vu0_rotate_lanes(y);

    matrix[3] = w;
    matrix[2] = z;
    matrix[1] = y;
    matrix[0] = x;
}

/* A flat vector of a length at an angle. */
static __inline__ vu0_q at_angle(vu0_q v, f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;
    vu0_q q = vu0_call_c60(angle, vf15);

    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const_q(0, 0)));
}

static __inline__ void turn_to(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    *out = r[0];
}

static __inline__ void lower(vu0_q *v, f32 z) {
    *v = vu0_sub_z(*v, vu0_float_x(z));
}

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

/* The places of two joints. */
static __inline__ void joint_points(Moby *moby, const Joints *list, vu0_q *points) {
    Joints joints = *list;

    func_0046CA10(moby, 2, &joints, points);
}

static __inline__ void turn_vertex(Vertex *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    vec_unpack((f32 *)out, r[0]);
}

#define turn_acc(v, m, acc)                                                                          \
    ({                                                                                               \
        vu0_q r_, v_ = (v);                                                                          \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v_));                       \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v_));            \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"((m)[2]), "j"(v_));            \
        __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"((m)[3]), "j"(v_));               \
        r_;                                                                                          \
    })

/* Draws the flame of a thruster. */
void func_004259F0(Moby *moby) {
    Quad quad;
    vu0_q matrix[4];
    vu0_q points[2];
    vu0_q front;
    vu0_q side;
    vu0_q forward;
    vu0_q back;
    vu0_q offset;
    vu0_q up;
    vu0_q right;
    Moby *pack;
    Flame *flame;
    s32 left;
    s32 i;
    s32 acc;
    vu0_q xy;
    vu0_q w;

    for (left = 3; left != -1; left--) {
    }
    flame = moby->vars;
    for (left = 1; left != -1; left--) {
    }
    pack = D_0021EDB8->f23E0;
    if (pack == 0) {
        return;
    }
    if (pack->classId != 0x260 && pack->classId != 0x96C) {
        return;
    }
    quad.registers[2] = 0xFF9000000260UL;
    quad.registers[3] = 0x8000000048UL;
    quad.registers[0] = 0;
    if (func_00525190(D_0021EDB8) == 2) {
        offset = at_angle(offset, func_00453B10(D_0021EDB8->f19B0, flame->f04 ? 1.5707964f : -1.5707964f), D_0021E6E4);
        back = at_angle(back, func_00453B10(D_0021EDB8->f19B0, 3.1415927f), D_0021E6DC);
        back = vu0_add_xyz(back, D_0021EDB8->fA0);
        back = vu0_add_xyz(back, offset);
        back = vu0_add_z(back, vu0_load_x(D_0021E6E0));
        points[0] = points[1] = back;
        points[1] = vu0_add_z(points[1], vu0_load_x(D_0021E6E8));
    } else if (flame->f04 != 0) {
        joint_points(pack, D_0021E6F0, points);
    } else {
        joint_points(pack, D_0021E6F8, points);
    }
    xy = vu0_pair_const_q(0, 0x3F800000);
    up = vu0_join(xy, vu0_pair_const_q(0, 0));
    front = vu0_sub_xyz(points[0], points[1]);
    vu0_normalize(&front);
    front = vu0_set_w(front, vu0_w_bits(0));
    side = vu0_cross_xyz(up, front, up);
    vu0_normalize(&side);
    w = vu0_w_bits(0);
    side = vu0_set_w(side, w);
    matrix[0] = side;
    matrix[1] = vu0_set_w(vu0_cross_xyz(front, side, front), w);
    matrix[2] = front;
    ((f32 *)points)[0] = 1.0f;
    copy_rows(moby->basis, matrix);
    moby->position = matrix[3];
    {
        vu0_q view[4];
        vu0_q local[4];
        vu0_q glow[4];
        vu0_q place;
        s32 j;

        unit_matrix(local);
        local[3] = vu0_join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0xBD99999A, 0x3F800000));
        view[0] = turn_acc(local[0], matrix, acc);
        view[1] = turn_acc(local[1], matrix, acc);
        view[2] = turn_acc(local[2], matrix, acc);
        view[3] = turn_acc(local[3], matrix, acc);
        quad.registers[1] = func_00448F98(12, 1);
        for (i = 0; i < 4; i++) {
            quad.color[i] = 0x80808080;
            if (i == 0 || i == 2) {
                quad.corner[i] = vu0_scale_xyz(D_0021E6D4[i], vu0_load_x(flame->f2C));
            } else {
                quad.corner[i] = vu0_scale_xyz(D_0021E6D4[i], vu0_load_x(flame->f2C));
                lower(&quad.corner[i], func_004725D8(0.0f, 0.1f));
            }
            quad.uv[i][0] = D_003CEDB0[i][0];
            quad.uv[i][1] = D_003CEDB0[i][1];
        }
        func_0044DB58(D_00221270, &quad, view, 0);
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 2) {
                quad.corner[i] = vu0_scale_xyz(D_0021E6D8[i], vu0_load_x(flame->f2C));
            } else {
                quad.corner[i] = vu0_scale_xyz(D_0021E6D8[i], vu0_load_x(flame->f2C));
                lower(&quad.corner[i], func_004725D8(0.0f, 0.1f));
            }
        }
        func_0044DB58(D_00221270, &quad, view, 0);
        quad.registers[1] = func_00448F98(11, 1);
        forward = vu0_sub_xyz(D_00229BC0[0], glow[3]);
        place = vu0_add_xyz(vu0_scale_xyz(matrix[2], vu0_const_x(0xBE051EB8)), matrix[3]);
        vu0_normalize(&forward);
        right = vu0_cross_xyz(forward, D_0021EDB8->f270, forward);
        right = vu0_resize_at(&right, -1.0f);
        glow[0] = forward;
        glow[1] = right;
        glow[2] = vu0_cross_xyz(right, forward, right);
        quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x7F2020FF;
        glow[3] = place;
        for (j = 0; j < 4; j++) {
            quad.corner[j] = vu0_scale_xyz(D_0021E6D4[j], vu0_const_x(0x3DCCCCCD));
            turn_to(&quad.corner[j], quad.corner[j], glow);
        }
        func_0044DB58(D_00221270, &quad, 0, 0);
        func_0044DE80(D_00221270, 6, func_00448F98(13, 1), 0);
        func_0044DE80(D_00221270, 0x42, quad.registers[3], 0);
        func_0044DE80(D_00221270, 8, 0, 0);
        func_0044DE80(D_00221270, 0x14, 0xFF9000000260UL, 0);
        func_0044DE80(D_00221270, 0x4A, 0, 0);
        func_0044AD28();
        for (i = 0; i < 196; i++) {
            turn_vertex(&D_002224A0[i], vu0_scale_xyz(D_0021E6D0[i], vu0_load_x(flame->f20)), matrix);

            D_003CE400[i][1] -= 0.025f;
            if (D_003CE400[i][1] < -7.0f) {
                D_003CE400[i][1] += 7.0f;
            }
        }
        func_0044CC28(0x94, D_002224A0, D_003CEA20, D_003CE400, 1);
        func_0044CC28(0x32, &D_002224A0[0x92], &D_003CEA20[0x92], &D_003CE400[0x92], 1);
    }
}
