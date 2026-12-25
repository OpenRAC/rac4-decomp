/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    s64 tag[4];
} Quad;

typedef struct {
    u8 p0[0x270];
    vu0_q f270;
} Target;

typedef struct {
    u8 p0[8];
    u32 f8;
    u8 pC[0x30 - 0xC];
    vu0_q f30;
    Target *f40;
} Vars;

typedef struct {
    u8 p0[0xAC];
    Vars *vars;
} Obj;

typedef struct { f32 x, y, z; } Point;
typedef struct { f32 s, t; } Uv;
typedef struct { vu0_q f0; u8 p10[0x470 - 0x10]; } Camera;

extern s32 D_0021DD9C;
extern Camera D_0022CDC0[];
extern u8 D_00222590[4];
s32 D_002213C8 = 0x15;
f32 D_002213CC = 3.0f;
f32 D_002213D0 = 0.3f;
f32 D_002213D4 = 1.125f;
u32 D_002213D8 = 0x18000000;
extern vu0_q D_L41_00381650[];
extern vu0_q D_L41_00383180[];
vu0_q *D_00221414 = D_L41_00381650;
vu0_q *D_00221418 = D_L41_00383180;
extern Point D_L41_003765A0[];
extern Uv D_L41_00382870[];
extern s16 D_L41_00383780[][4];
extern u64 func_00448F98(s32, s32);
extern void func_0044DE80(void *, s32, u64, s32);
extern void func_0044CC28(s32, void *, void *, void *, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern void func_0044AD28(void);

static __inline__ void unpack(f32 *x, f32 *y, f32 *z, const vu0_q *v) {
    *x = vec_x(*v);
    *y = vec_y(*v);
    *z = vec_z(*v);
}

static __inline__ void place(f32 *p, vu0_q v) {
    vu0_q out[1];
    f32 x, y, z;

    out[0] = v;
    unpack(&x, &y, &z, &out[0]);
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

/* Draws a shield's sphere: 290 points turned to face the camera, drawn as three strips, then a ring of 32 quads. */
void func_L41_00415EA0(Obj *obj) {
    Quad quad;
    vu0_q basis[4];
    vu0_q view, side, axis, pos, front, right, up, k;
    Vars *vars;
    u32 color, tint;
    s32 i, j, n;

    for (n = 3; n != -1; n--) {
    }
    vars = obj->vars;
    quad.tag[1] = func_00448F98(D_002213C8, 1);
    quad.tag[2] = 0xFF9000000260;
    quad.tag[3] = 0x8000000044;
    quad.tag[0] = 0;
    func_0044DE80(D_00222590, 0x47, 0x53001, 0);
    pos = vars->f30;
    axis = vu0_scale_xyz(vars->f40->f270, vu0_const_x(0xBF800000));
    view = vu0_sub_xyz(D_0022CDC0[D_0021DD9C].f0, pos);
    vu0_normalize(&view);
    front = view;
    side = vu0_cross_xyz(view, axis, view);
    vu0_normalize(&side);
    right = side;
    basis[0] = front;
    basis[1] = right;
    up = vu0_cross_xyz(right, front, right);
    basis[2] = up;
    basis[3] = pos;
    k = vu0_load_x(D_002213CC);
    front = vu0_scale_xyz(front, k);
    right = vu0_scale_xyz(right, k);
    up = vu0_scale_xyz(up, k);
    basis[0] = front;
    basis[1] = right;
    basis[2] = up;
    color = D_002213D8 | vars->f8;
    quad.color[3] = color;
    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[0] = color;
    func_0044DE80(D_00222590, 6, func_00448F98(D_002213C8, 1), 0);
    func_0044DE80(D_00222590, 0x42, 0x8000000044, 0);
    func_0044DE80(D_00222590, 8, 0, 0);
    func_0044DE80(D_00222590, 0x14, 0xFF9000000260, 0);
    func_0044DE80(D_00222590, 0x4A, 0, 0);
    func_0044AD28();
    {
        u32 colors[290];
        Point *points;
        Uv *uvs;

        for (j = 0; j < 290; j++) {
            place(&D_L41_003765A0[j].x, vu0_turn4(D_00221414[j], basis));
            colors[j] = quad.color[0];
        }
        points = D_L41_003765A0;
        uvs = D_L41_00382870;
        func_0044CC28(0x94, &points[0], &colors[0], &uvs[0], 1);
        func_0044CC28(0x6D, &points[0x92], &colors[0x92], &uvs[0x92], 1);
        func_0044CC28(0x24, &points[0xFE], &colors[0xFE], &uvs[0xFE], 1);
    }
    {
        f32 inner, outer;
        quad.tag[1] = func_00448F98(0xB, 1);
        quad.tag[3] = 0x8000000048;
        inner = D_002213D0;
        outer = inner * D_002213D4;
        tint = vars->f8 | 0x40000000;
        quad.color[3] = 0;
        quad.color[1] = tint;
        quad.color[0] = tint;
        quad.color[2] = 0;
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 4; j++) {
                s32 k = D_L41_00383780[i][j];
                if (j >= 2) {
                    quad.v[j] = vu0_scale_xyz(D_00221418[k], vu0_float_x(outer));
                } else {
                    quad.v[j] = vu0_scale_xyz(D_00221418[k], vu0_float_x(inner));
                }
            }
            quad.uv[0] = 0.5f;
            quad.uv[1] = 0.5f;
            quad.uv[2] = 0.5f;
            quad.uv[3] = 0.5f;
            quad.uv[4] = 0.5f;
            quad.uv[5] = 1.0f;
            quad.uv[6] = 0.5f;
            quad.uv[7] = 1.0f;
            func_0044DB58(D_00222590, &quad, basis, 0);
        }
    }
}
