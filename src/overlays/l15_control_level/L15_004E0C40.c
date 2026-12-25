/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

/*
 * The colours and the texture corners of the quad that is drawn.
 */
typedef struct {
    s32 *f0;
    s32 *f4;
} Tables;

typedef struct {
    u8 pad0[0x108];
    u8 *bones;
    u8 pad10C[0x1B4 - 0x10C];
    f32 f1B4;
    u8 pad1B8[0x2B0 - 0x1B8];
    vu0_q f2B0;
    vu0_q f2C0;
} Vars;

extern s32 D_0021DDB8;

/*
 * The quad that is drawn: its four points, then its colours and texture corners.
 */
extern vu0_q *D_00222490;
extern Tables D_00222494;

/*
 * The axes of the camera.
 */
extern vu0_q D_0022CCE0[];

/*
 * The corners of a quad around its centre, and the texture corners of the glow.
 */
extern vu0_q D_003AAE60[];
extern u8 D_003AAEA0[];

/*
 * Four points of the finished state that glow as well.
 */
extern vu0_q D_0039A930;
extern vu0_q D_0039A940;
extern vu0_q D_0039A950;
extern vu0_q D_0039A960;

/* The shape of the beams, 16 numbers for each of the four that are drawn. */
extern f32 D_0039ABD0[];
extern f32 D_0039AA50[];
extern f32 D_0039AD50[];

s32 D_00222130 = 0;

extern s32 func_001633D0(void);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *context, s32 texture);
extern void func_0044DAB0(void *p, s32 flags);
extern void func_00453718(
    s32 *to,
    void *from,
    s32 bytes
);
extern f32 func_00453940(f32);
extern s32 func_00453C68(
    s32 from,
    s32 to,
    f32 part
);
extern void func_0046C978(void *, s32, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_004756E0(
    vu0_q from,
    vu0_q to,
    f32 part
);
extern void func_L15_004DEB98(u8 *, s32, f32);
extern void func_L15_004DF5A8(u8 *, s32);
extern void func_L15_004DFDB8(vu0_q);
extern void func_L15_004E0980(
    vu0_q start,
    vu0_q end,
    s32 points,
    s32 a3,
    f32 *widths,
    f32 *across,
    f32 *along,
    s32 color,
    f32 alpha
);

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    v = vu0_resize_in(v, length, saved);
    return v;
}

/* The quadword at p. */
static __inline__ vu0_q load(const vu0_q *p) {
    return *p;
}

/* The point v moved by the matrix m. */
static __inline__ void transform(vu0_q *out, const vu0_q *m, vu0_q v) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, load(m), m[1], m[2], m[3], acc);
    *out = r[0];
}

/*
 * A matrix that faces the camera: the view direction, the two axes across it scaled to the size of the quad, and a
 * position pushed along the view direction.
 */
static __inline__ void face_camera(vu0_q *m, const vu0_q *pos, f32 length, vu0_q size) {
    vu0_q forward = D_0022CCE0[0];
    vu0_q right = vu0_scale_xyz(D_0022CCE0[1], size);
    vu0_q up = vu0_scale_xyz(D_0022CCE0[2], size);
    vu0_q centre = vu0_set_w(vu0_add_apart_xyz(resize(forward, -length), *pos), vu0_w_const(0x3F80));

    m[0] = forward;
    m[1] = right;
    m[2] = up;
    m[3] = centre;
}

/* Draws one textured quad at pos that faces the camera. */
static __inline__ void draw_quad(const vu0_q *pos, f32 length, vu0_q size) {
    vu0_q m[4];
    s32 i;

    face_camera(m, pos, length, size);
    for (i = 0; i < 4; i++) {
        transform(&D_00222490[i], m, D_003AAE60[i]);
    }
    func_0044DAB0(&D_00222490, 1);
}

/* Entry i of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The size of the glow at the ends of the beams, for each of its two layers. */
static __inline__ vu0_q outer_size(void) {
    return vu0_const_x(0x3F400000);
}

static __inline__ vu0_q inner_size(void) {
    return vu0_const_x(0x3F19999A);
}

/*
 * Draws the glow of the object: particles, the two beams and the camera-facing glow quads. colour is read before it is
 * set, as on the disc: the first four stores put an unset $s7 into the colours of the quad, which are set again later.
 */
void func_L15_004E0C40(u8 *moby) {
    vu0_q v0;
    vu0_q v1;
    Vars *pv = *(Vars **)(moby + 0xAC);
    f32 glow, width, len, size;
    s32 colour;
    s32 vf15;

    if (moby[0x69] == 3) {
        func_0046C978(pv->bones, 8, &v0);
        func_0046C978(pv->bones, 9, &v1);
        if (!(D_00222130 & 7)) {
            func_L15_004DEB98(moby, 0, pv->f1B4);
            func_L15_004DEB98(moby, 1, pv->f1B4);
        }
        func_L15_004E0980(v1, pv->f2C0, 0x66, 0x10, D_0039ABD0, D_0039AA50, D_0039AD50, 0xA0FF1F7F, 0.75f);
        func_L15_004E0980(v0, pv->f2B0, 0x66, 0x10, D_0039ABD0 + 16, D_0039AA50 + 16, D_0039AD50 + 16, 0xA0FF1F7F, 0.75f);
        func_L15_004E0980(v1, pv->f2C0, 0x66, 0x10, D_0039ABD0 + 32, D_0039AA50 + 32, D_0039AD50 + 32, 0xA0FF7F7F, 0.525f);
        func_L15_004E0980(v0, pv->f2B0, 0x66, 0x10, D_0039ABD0 + 48, D_0039AA50 + 48, D_0039AD50 + 48, 0xA0FF7F7F, 0.525f);
    } else {
        func_0046C978(moby, 3, &v1);
        func_0046C978(moby, 2, &v0);
        func_L15_004E0980(v1, pv->f2C0, 0x66, 0x10, D_0039ABD0, D_0039AA50, D_0039AD50, 0xA0FF0000, 0.5f);
        func_L15_004E0980(v0, pv->f2B0, 0x66, 0x10, D_0039ABD0 + 16, D_0039AA50 + 16, D_0039AD50 + 16, 0xA0FF0000, 0.5f);
        func_L15_004E0980(v1, pv->f2C0, 0x66, 0x10, D_0039ABD0 + 32, D_0039AA50 + 32, D_0039AD50 + 32, 0xFFFF7F7F, 0.35f);
        func_L15_004E0980(v0, pv->f2B0, 0x66, 0x10, D_0039ABD0 + 48, D_0039AA50 + 48, D_0039AD50 + 48, 0xFFFF7F7F, 0.35f);
    }
    func_L15_004DF5A8(moby, 0);
    func_L15_004DF5A8(moby, 1);
    func_L15_004DF5A8(moby, 0);
    func_L15_004DF5A8(moby, 1);
    D_00222130++;
    if (func_001633D0() & 1) {
        if (D_00222130 & 1) {
            f32 t = func_004725D8(0.0f, 1.0f);

            func_L15_004DFDB8(func_004756E0(v1, pv->f2C0, t));
        } else {
            f32 t = func_004725D8(0.0f, 1.0f);

            func_L15_004DFDB8(func_004756E0(v0, pv->f2B0, t));
        }
    }
    func_004756E0(v0, v1, 0.5f);
    if (moby[0x69] == 3) {
        vu0_q pair;
        f32 sc[2];

        func_0046C978(pv->bones, 8, &v0);
        func_0046C978(pv->bones, 9, &v1);
        pair = vu0_call_c60(*(f32 *)(moby + 0xF8), vf15);
        sc[0] = vec_x(pair);
        sc[1] = vec_x(__builtin_prot3w(pair));
        func_004756E0(v0, v1, 0.5f);
    } else {
        vu0_q pair;
        f32 sc[2];

        func_0046C978(moby, 2, &v0);
        func_0046C978(moby, 3, &v1);
        pair = vu0_call_c60(*(f32 *)(moby + 0xF8), vf15);
        sc[0] = vec_x(pair);
        sc[1] = vec_x(__builtin_prot3w(pair));
        func_004756E0(v0, v1, 0.5f);
    }

    glow = func_00453940((f32)(D_0021DDB8 % 10) / 10.0f * 2.0f * 3.14159265f - 3.14159265f) * 0.5f + 0.5f;
    width = (glow * 0.5f + 0.5f + 0.5f) * 0.75f;
    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, 0x4B);
    D_00222494.f0[0] = colour;
    D_00222494.f0[1] = colour;
    D_00222494.f0[2] = colour;
    D_00222494.f0[3] = colour;
    func_00453718(D_00222494.f4, entry(D_003AAEA0, 3), 0x20);
    if (moby[0x69] == 3) {
        len = 0.25f;
        colour = func_00453C68(0x7FFF1F7F, 0xFFFF1F7F, glow);
        size = 1.5f;
    } else {
        len = 0.0f;
        colour = func_00453C68(0x7FFF2F2F, 0xFFFF2F2F, glow);
        size = 1.0f;
    }
    draw_quad(&v0, len, vu0_float_x(width * size));
    draw_quad(&v1, len, vu0_float_x(width * size));
    draw_quad(&pv->f2B0, 0.0f, outer_size());
    draw_quad(&pv->f2C0, 0.0f, outer_size());
    if (moby[0x69] == 3) {
        draw_quad(&D_0039A950, 0.0f, vu0_float_x(width));
        draw_quad(&D_0039A930, 0.0f, vu0_float_x(width));
        draw_quad(&D_0039A960, 0.0f, vu0_float_x(width));
        draw_quad(&D_0039A940, 0.0f, vu0_float_x(width));
    }
    colour &= 0xFFFFFF;
    colour |= 0xFF000000;
    D_00222494.f0[0] = colour;
    D_00222494.f0[1] = colour;
    D_00222494.f0[2] = colour;
    D_00222494.f0[3] = colour;
    draw_quad(&v0, len, vu0_float_x(width * 0.8f * size));
    draw_quad(&v1, len, vu0_float_x(width * 0.8f * size));
    draw_quad(&pv->f2B0, 0.0f, inner_size());
    draw_quad(&pv->f2C0, 0.0f, inner_size());
    if (moby[0x69] == 3) {
        draw_quad(&D_0039A950, 0.0f, vu0_float_x(width * 0.8f));
        draw_quad(&D_0039A930, 0.0f, vu0_float_x(width * 0.8f));
        draw_quad(&D_0039A960, 0.0f, vu0_float_x(width * 0.8f));
        draw_quad(&D_0039A940, 0.0f, vu0_float_x(width * 0.8f));
    }
}
