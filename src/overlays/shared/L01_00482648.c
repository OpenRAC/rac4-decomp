/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-strict-aliasing -G16 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    s32 outline;
    s32 f04;
    u8 f08[4];
    u8 f0C[4];
    s32 f10;
    u8 pad14[0xC];
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23;
    f32 f24;
    s32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    u8 pad38[8];
    TexCoord f40[4];
    vu0_q f60;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    s32 count;
    u8 pad04[0xC];
    struct { vu0_q q; } points[1];
} Outline;

typedef struct {
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
    u32 *clear;
} DrawContext;

extern s32 D_0021DDB8;
extern s32 D_00220438[1];
f32 D_00221AC0[4] = {4.0f, 5.0f, 2.0f, 3.0f};
extern DrawContext D_00222B10;
/* The clear list of the draw context, by its own address. */
extern struct { u32 *list; } D_00222B1C;
extern Outline *D_00297680[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_0044D9E8(void *, s32, const void *, const void *, const void *, s32, s32);
extern void func_0044DE80(void *, s32, u64, s32);
extern void func_00453630(void *, s32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern u32 func_00453C68(u32, u32, f32);

/* The quadword of two pairs of floats. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Writes the first two lanes of a vector as a texture coordinate. */
static __inline__ void put_coord(TexCoord *out, vu0_q v) {
    vu0_q r[1];

    r[0] = v;
    *out = *(TexCoord *)r;
}

/* A point turned about a pivot, its offset scaled by lanes first. */
static __inline__ vu0_q turn_flat(vu0_q point, vu0_q pivot, vu0_q scale, f32 c, f32 s, vu0_q none) {
    vu0_q way = vu0_mul_xyz(vu0_sub_xyz(point, pivot), scale);
    vu0_q r = pivot;
    f32 x = vec_x(way);
    f32 y = vec_y(way);

    r = vu0_add_xyz(r, vu0_scale_xyz(way, vu0_float_x(c)));
    return vu0_add_xyz(r, vu0_join(vu0_xy_floats(y * s, -x * s), none));
}

/* Draws a flat outline from the table: one plain pass, then four texture layers whose coordinates turn with time,
 * and a dark cover when f22 is high. */
void func_L01_00482648(Moby *moby) {
    vu0_q turned[64];
    u32 *clear;
    Vars *vars;
    f32 size, still;
    Outline *outline;
    s32 left;
    s32 solid;
    s32 i;
    s32 layer;
    u32 color;

    for (left = 63; left != -1; left--) {
    }
    clear = D_00222B1C.list;
    size = 80.0f;
    vars = moby->vars;
    outline = D_00297680[vars->outline];
    solid = 0;
    if (vars->f08[3] & 0x80) {
        solid = 1;
        if (vars->f20 || vars->f21) solid = 0;
    }
    if (solid) {
        func_0044D2B8(&D_00222B10, 4, 1, 1);
    } else {
        func_0044D2B8(&D_00222B10, 2, 1, 1);
    }
    func_0044D538(&D_00222B10, 0x16);
    {
    u32 color = (vars->f08[3] << 24) | (vars->f08[2] << 16) | (vars->f08[1] << 8) | vars->f08[0];
    if (vars->f20 || vars->f21) {
        s32 first = vars->f20 * 2;
        s32 last = vars->f21 * 2;
        u32 faded = color & 0xFFFFFF;

        for (i = 0; i < outline->count; i++) {
            if (i <= first) {
                D_00222B10.colors[i] = func_00453C68(faded, color, (f32)(i / 2) / (f32)vars->f20);
            } else if (i >= outline->count - last) {
                D_00222B10.colors[i] = func_00453C68(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->f21);
            } else {
                D_00222B10.colors[i] = color;
            }
            D_00222B10.points[i] = outline->points[i].q;
        }
    } else {
        for (i = 0; i < outline->count; i++) {
            D_00222B10.colors[i] = color;
            D_00222B10.points[i] = outline->points[i].q;
        }
    }
    }
    func_00453630(D_00222B10.coords, outline->count * 8);
    func_0044D938(&D_00222B10, outline->count, 1, 1);
    if (vars->f24 != 0.0f) {
        f32 angle = (f32)(D_0021DDB8 % (s32)vars->f24) / vars->f24 * 2.0f * 3.14159274f - 3.14159274f;
        f32 c, s;
        vu0_q pivot;

        angle *= vars->f34;
        c = func_00453928(angle);
        s = func_00453940(angle);
        if (vars->f28) {
            pivot = moby->position;
        } else {
            pivot = vars->f60;
        }
        for (i = 0; i < outline->count; i++) {
            vu0_q rates = vu0_load_xy(vars->f2C, vars->f30);
            vu0_q none = vu0_z_const(0);

            turned[i] = turn_flat(D_00222B10.points[i], vu0_from_quad(pivot), join(rates, none), c, s, none);
        }
    }
    func_0044D538(&D_00222B10, vars->f04 + 0x62);
    color = (vars->f0C[3] << 24) | (vars->f0C[2] << 16) | (vars->f0C[1] << 8) | vars->f0C[0];
    if (vars->f20 || vars->f21) {
        s32 first = vars->f20 * 2;
        s32 last = vars->f21 * 2;
        u32 faded = color & 0xFFFFFF;

        for (i = 0; i < outline->count; i++) {
            if (i <= first) {
                D_00222B10.colors[i] = func_00453C68(faded, color, (f32)(i / 2) / (f32)vars->f20);
            } else if (i >= outline->count - last) {
                D_00222B10.colors[i] = func_00453C68(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->f21);
            } else {
                D_00222B10.colors[i] = color;
            }
            *(clear + i) = D_00222B10.colors[i] & 0xFFFFFF;
        }
    } else {
        for (i = 0; i < outline->count; i++) {
            D_00222B10.colors[i] = color;
            *(clear + i) = D_00222B10.colors[i] & 0xFFFFFF;
        }
    }
    still = 0.0f;
    for (layer = 0; layer < 4; layer++) {
        s32 at = layer * 4;
        f32 scale;
        vu0_q offset;

        if (layer & 1) {
            if (vars->f10) {
                func_0044D2B8(&D_00222B10, 0xB, 1, 1);
            } else {
                func_0044D2B8(&D_00222B10, 9, 1, 1);
            }
        } else {
            func_0044D2B8(&D_00222B10, 8, 1, 1);
        }
        if (vars->f22 == 0 && layer == 3) {
            func_0044DE80(&D_00222B10, 0x47, 0x51001, 0);
        }
        scale = *(f32 *)(at + (u32)D_00221AC0) / size;
        offset = pcpyld_asm(0, vu0_load_xy(vars->f40[layer].u, vars->f40[layer].v));
        if (vars->f24 != still) {
            for (i = 0; i < outline->count; i++) {
                put_coord(&D_00222B10.coords[i], vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(turned[i], vars->f60), vu0_float_x(scale)), vu0_from_quad(offset)));
            }
        } else {
            for (i = 0; i < outline->count; i++) {
                put_coord(&D_00222B10.coords[i], vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(D_00222B10.points[i], vars->f60), vu0_float_x(scale)), vu0_from_quad(offset)));
            }
        }
        if (vars->f22 == 0 && layer == 3) {
            func_0044D9E8(&D_00222B10, i, D_00222B10.points, clear, D_00222B10.coords, 1, 1);
        } else {
            func_0044D938(&D_00222B10, i, 1, 1);
        }
    }
    if (vars->f22 > 0x80) {
        func_0044D538(&D_00222B10, 0x16);
        i = 0;
        func_0044D2B8(&D_00222B10, 8, 1, 1);
        D_00220438[0] |= 1;
        color = vars->f22 << 24;
        for (; i < outline->count; i++) {
            D_00222B10.colors[i] = color;
        }
        func_0044D938(&D_00222B10, i, 1, 1);
    }
}
