/* Not matching yet: SIZE ours 1360 / disc 1368 (tools/try_func.py func_L01_00451D68 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} Quad;

typedef struct {
    u8 p0[0x330];
    f32 f330;
} Vars;

typedef struct {
    u8 p0[0x23];
    u8 f23;
    u8 p24[0xAC - 0x24];
    Vars *vars;
} Obj;

extern u8 D_00222B10[4];
extern vu0_q D_002301C0;
extern s32 D_0021E824;
s32 D_00221650 = 0;
s32 D_00221654 = 0;
f32 D_00221658 = 0;
f32 D_0022165C = 0;
s32 D_00221660 = 0;
f32 D_00221664 = 0;
s32 D_00221668 = 0;
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);

#define RS(v, l) resize(v, l)
#define F(d, a) d = difference(&start, &end); a = unit(d)

#define CR(o, a, b) vu0_cross_xyz(o, a, b)

#define side2 side
#define DS
#define end_side2 end_side
#define DE

#define view side
#define view2 side2
#define DV


#define end_view end_side
#define end_view2 end_side2
#define DW

/* Returns the vector scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;
    vu0_normalize(&r);
    return r;
}

/* Returns a minus b in x, y and z. */
static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*a, *b);
}

/* Returns the vector scaled to the length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];
    return vu0_resize_in(v, length, saved);
}

/* Draws one segment of a beam between two points: a scrolling strip that faces the camera, and a second one over it with its own color and width. */
void func_L01_00451D68(Obj *beam, vu0_q start, vu0_q end) {
    Vars *vars = beam->vars;
    Quad quad;
    vu0_q along, side, end_side, delta, offset;
    u32 color, color2;
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    if (D_00221668) {
        func_L01_0055B1C0(&quad, D_00221660, 0, 0x80);
    } else {
        func_L01_0055B1C0(&quad, D_00221660, 1, 0x80);
    }
    color = D_00221650;
    if (D_0021E824 == 1) {
        color &= 0xFFFFFF;
        color |= beam->f23 * 0x1000000;
    }
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] = quad.uv[i * 2] - vars->f330;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    delta = difference(&start, &end);
    along = unit(delta);
    side = vu0_sub_xyz(start, D_002301C0);
    end_side = vu0_sub_xyz(end, D_002301C0);
    delta = vu0_copy(along);
    side = vu0_cross_xyz(side, delta, side);
    side = resize(side, D_00221658);
    offset = vu0_copy(side);
    end_side = vu0_cross_xyz(end_side, along, end_side);
    end_side = resize(end_side, D_0022165C);
    quad.v[0] = vu0_sub_xyz(start, offset);
    quad.v[1] = vu0_add_xyz(start, offset);
    quad.v[2] = vu0_sub_xyz(end, end_side);
    quad.v[3] = vu0_add_xyz(end, end_side);
    func_0044DB58(D_00222B10, &quad, 0, 0);
    if (D_00221668) {
        func_L01_0055B1C0(&quad, D_00221660, 0, 0x80);
    } else {
        func_L01_0055B1C0(&quad, D_00221660, 1, 0x80);
    }
    color2 = D_00221654;
    if (D_0021E824 == 1) {
        color2 &= 0xFFFFFF;
        color2 |= beam->f23 * 0x1000000;
    }
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color2;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] = quad.uv[i * 2] - vars->f330;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    delta = difference(&start, &end);
    along = unit(delta);
    side = vu0_sub_xyz(start, D_002301C0);
    end_side = vu0_sub_xyz(end, D_002301C0);
    side = vu0_cross_xyz(side, along, side);
    side = resize(side, D_00221658 * D_00221664);
    end_side = vu0_cross_xyz(end_side, along, end_side);
    end_side = resize(end_side, D_0022165C * D_00221664);
    quad.v[0] = vu0_sub_xyz(start, side);
    quad.v[1] = vu0_add_xyz(start, side);
    quad.v[2] = vu0_sub_xyz(end, end_side);
    quad.v[3] = vu0_add_xyz(end, end_side);
    func_0044DB58(D_00222B10, &quad, 0, 0);
}
