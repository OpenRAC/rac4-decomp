/* cflags: @divpad -mvu0-use-vf0-vf2 -fno-strict-aliasing -G16 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    vu0_q f0;
    u8 pad10[0x1F4];
    u8 f204;
    u8 pad205[0xB];
    s32 f210;
    u8 f214[4];
    u8 f218[4];
    s32 f21C;
    u8 pad220[0xC];
    u8 f22C;
    u8 f22D;
    u8 pad22E[2];
    f32 f230;
    s32 f234;
    f32 f238;
    f32 f23C;
    f32 f240;
    u8 pad244[8];
    f32 f24C;
    TexCoord f250[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    struct { vu0_q q; } points[1];
} Outline;

extern s32 D_0021DDB8;
extern s32 D_00220438[1];
f32 D_002218D0[4] = {4.0f, 5.0f, 2.0f, 3.0f};
typedef struct {
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
} DrawContext;

extern DrawContext D_00222B10;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_0044D9E8(void *, s32, const void *, const void *, const void *, s32, s32);
extern void func_0044DE80(void *, s32, u64, s32);
extern void func_00453630(void *, s32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern u32 func_00453C68(u32, u32, f32);

/* v with the x lane of other. */
static __inline__ vu0_q copy_x(vu0_q v, vu0_q other) {
    __asm__("vmove.x %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/* v with the y lane of other. */
static __inline__ vu0_q copy_y(vu0_q v, vu0_q other) {
    __asm__("vmove.y %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/* Draws a flat outline: one plain pass, then four texture layers whose coordinates follow the camera point
 * center, and a dark cover when f204 is high. The points turned about the pivot are stored and not read again,
 * as on the disc. */
void func_L01_0046B7D8(Moby *moby, const Outline *outline, vu0_q center) {
    f32 d[2];
    vu0_q pivot[1];
    TexCoord turned[64];
    u32 clear[64];
    Vars *vars = moby->fAC;
    f32 size = 80.0f;
    s32 layers = 4;
    const f32 *sizes = D_002218D0;
    s32 solid;
    s32 i;
    s32 layer;
    u32 color;

    solid = 0;
    if (vars->f214[3] & 0x80) {
        solid = 1;
        if (vars->f22C || vars->f22D) solid = 0;
    }
    if (solid) {
        func_0044D2B8(&D_00222B10, 4, 1, 1);
    } else {
        func_0044D2B8(&D_00222B10, 2, 1, 1);
    }
    func_0044D538(&D_00222B10, 0x16);
    {
        u32 color = (vars->f214[3] << 24) | (vars->f214[2] << 16) | (vars->f214[1] << 8) | vars->f214[0];
        if (vars->f22C || vars->f22D) {
            s32 first = vars->f22C * 2;
            s32 last = vars->f22D * 2;
            u32 faded = color & 0xFFFFFF;

            for (i = 0; i < outline->count; i++) {
                if (i <= first) {
                    D_00222B10.colors[i] = func_00453C68(faded, color, (f32)(i / 2) / (f32)vars->f22C);
                } else if (i >= outline->count - last) {
                    D_00222B10.colors[i] = func_00453C68(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->f22D);
                } else {
                    D_00222B10.colors[i] = color;
                }
                D_00222B10.points[i] = copy_x(D_00222B10.points[i], ((vu0_q *)outline)[i + 1]);
                D_00222B10.points[i] = copy_y(D_00222B10.points[i], ((vu0_q *)outline)[i + 1]);
                D_00222B10.points[i] = vu0_copy_z(D_00222B10.points[i], ((vu0_q *)outline)[i + 1]);
                D_00222B10.points[i] = vu0_add_z(D_00222B10.points[i], vu0_load_x(vars->f24C));
            }
        } else {
            for (i = 0; i < outline->count; i++) {
                D_00222B10.colors[i] = color;
                D_00222B10.points[i] = copy_x(D_00222B10.points[i], ((vu0_q *)outline)[i + 1]);
                D_00222B10.points[i] = copy_y(D_00222B10.points[i], ((vu0_q *)outline)[i + 1]);
                D_00222B10.points[i] = vu0_copy_z(D_00222B10.points[i], ((vu0_q *)outline)[i + 1]);
                D_00222B10.points[i] = vu0_add_z(D_00222B10.points[i], vu0_load_x(vars->f24C));
            }
        }
    }
    func_00453630(D_00222B10.coords, outline->count * 8);
    func_0044D938(&D_00222B10, outline->count, 1, 1);
    if (vars->f230 != 0.0f) {
        f32 angle = (f32)(D_0021DDB8 % (s32)vars->f230) / vars->f230 * 2.0f * 3.14159274f - 3.14159274f;
        f32 c, s;

        angle *= vars->f240;
        c = func_00453928(angle);
        s = func_00453940(angle);
        if (vars->f234) {
            pivot[0] = moby->f10;
        } else {
            pivot[0] = center;
        }
        for (i = 0; i < outline->count; i++) {
            d[0] = (vu0_lane_x(D_00222B10.points[i]) - ((f32 *)pivot)[0]) * vars->f238;
            d[1] = (vu0_lane_y(D_00222B10.points[i]) - ((f32 *)pivot)[1]) * vars->f23C;
            turned[i].u = d[0] * c + d[1] * s + ((f32 *)pivot)[0];
            turned[i].v = d[1] * c - d[0] * s + ((f32 *)pivot)[1];
        }
    }
    func_0044D538(&D_00222B10, vars->f210 + 0x62);
    {
        color = (vars->f218[3] << 24) | (vars->f218[2] << 16) | (vars->f218[1] << 8) | vars->f218[0];
        if (vars->f22C || vars->f22D) {
            s32 first = vars->f22C * 2;
            s32 last = vars->f22D * 2;
            u32 faded = color & 0xFFFFFF;

            for (i = 0; i < outline->count; i++) {
                if (i <= first) {
                    D_00222B10.colors[i] = func_00453C68(faded, color, (f32)(i / 2) / (f32)vars->f22C);
                } else if (i >= outline->count - last) {
                    D_00222B10.colors[i] = func_00453C68(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->f22D);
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
    }
    for (layer = 0; layer < layers; layer++) {
        s32 at = layer * 4;
        f32 scale;
        f32 x, y;
        vu0_q origin;
        const TexCoord *offset;

        if (layer & 1) {
            if (vars->f21C) {
                func_0044D2B8(&D_00222B10, 0xB, 1, 1);
            } else {
                func_0044D2B8(&D_00222B10, 9, 1, 1);
            }
        } else {
            func_0044D2B8(&D_00222B10, 8, 1, 1);
        }
        if (vars->f204 == 0 && layer == 3) {
            func_0044DE80(&D_00222B10, 0x47, 0x51001, 0);
        }
        scale = *(f32 *)(at + (u32)sizes) / size;
        x = vec_x(vars->f0);
        y = vec_y(vars->f0);
        x += (f32)(s32)((vec_x(center) - x) * scale) / scale;
        y += (f32)(s32)((vec_y(center) - y) * scale) / scale;
        origin = vu0_from_quad(center);
        origin = vu0_set_x(origin, vu0_float_x(x));
        origin = vu0_set_y(origin, vu0_float_x(y));
        offset = &vars->f250[layer];
        for (i = 0; i < outline->count; i++) {
            vu0_q corner = vu0_to_quad(origin);

            D_00222B10.coords[i].u = (vu0_lane_x(D_00222B10.points[i]) - vec_x(corner)) * scale * vars->f238 + offset->u;
            D_00222B10.coords[i].v = (vu0_lane_y(D_00222B10.points[i]) - vec_y(corner)) * scale * vars->f23C + offset->v;
        }
        if (vars->f204 == 0 && layer == 3) {
            func_0044D9E8(&D_00222B10, i, D_00222B10.points, clear, D_00222B10.coords, 1, 1);
        } else {
            func_0044D938(&D_00222B10, i, 1, 1);
        }
    }
    if (vars->f204 > 0x80) {
        func_0044D538(&D_00222B10, 0x16);
        i = 0;
        func_0044D2B8(&D_00222B10, 8, 1, 1);
        D_00220438[0] |= 1;
        color = vars->f204 << 24;
        for (; i < outline->count; i++) {
            D_00222B10.colors[i] = color;
        }
        func_0044D938(&D_00222B10, i, 1, 1);
    }
}
