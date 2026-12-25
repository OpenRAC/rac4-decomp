/* Not matching yet: SIZE ours 2212 / disc 2260 (tools/try_func.py func_0044F938 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} Uv;

extern vu0_q *D_00221270;
extern struct {
    s32 *colors;
    Uv *uvs;
} D_00221274;
extern vu0_q D_00229BC0;
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_00476320(vu0_q *, const vu0_q *);
extern void func_004FE1F0(vu0_q *, f32);

static __inline__ vu0_q turned_by(vu0_q v, const vu0_q *m, s32 *acc) {
    return vu0_turn_acc(v, m, *acc);
}

/* The same, for a vector that is turned over and over. */
static __inline__ vu0_q turned_on(vu0_q v, const vu0_q *m) {
    return vu0_turn_self(v, m);
}

/* A point turned and moved by a matrix of four rows. */
static __inline__ vu0_q placed(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q r[1];

    r[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], *acc);
    return r[0];
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector made one long. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

static __inline__ vu0_q toward(vu0_q v) {
    vu0_q r = vu0_sub_xyz(v, D_00229BC0);

    vu0_normalize(&r);
    return r;
}

static __inline__ void toward_to(vu0_q *r, vu0_q v) {
    *r = vu0_sub_xyz(v, D_00229BC0);
    vu0_normalize(r);
}

/* How much of the colour a point has whose normal and line of sight are given. */
static __inline__ f32 facing(vu0_q normal, vu0_q sight, f32 start, f32 slope) {
    return (fabs_asm(dot(normal, sight)) - start) * slope;
}

static __inline__ f32 facing2(vu0_q normal, vu0_q sight, f32 start, f32 slope) {
    vu0_normalize(&sight);
    return (fabs_asm(dot(normal, sight)) - start) * slope;
}

static __inline__ f32 facing3(vu0_q normal, vu0_q place, f32 start, f32 slope) {
    vu0_q sight = vu0_sub_xyz(place, D_00229BC0);
    vu0_normalize(&sight);
    return (fabs_asm(dot(normal, sight)) - start) * slope;
}

static __inline__ vu0_q point_xz(f32 x, f32 z) {
    return vu0_from_quad(vu0_join(vu0_pair_mixed(x, 0.0f), vu0_pair_mixed(z, 0.0f)));
}

/* A point of the unit circle in the plane of x and z. */
static __inline__ vu0_q on_circle(vu0_q v, f32 angle) {
    f32 pair[2];
    f32 x, z;
    s32 vf15;

    { vu0_q y, lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    __asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
    pair[1] = vec_x(y); }
    x = pair[0];
    z = pair[1];
    return vu0_set_xyz(v, vu0_from_quad(vu0_join(vu0_pair_mixed(x, 0.0f), vu0_pair_mixed(z, 0.0f))));
}

/* Draws a sphere, or a cap of one, under a matrix as strips from the pole down, up to ten rings. The colour depends on how
 * squarely a point faces the camera; a negative count draws the rings without the fade from ring to ring. */
void func_0044F938(void *context, vu0_q *m, s32 texture, f32 scroll, s32 color, s32 rings, s32 mode, f32 start, f32 slope) {
    vu0_q turned[3];
    vu0_q spin[3];
    vu0_q pos;
    vu0_q place;
    vu0_q normal;
    vu0_q sight;
    f32 step;
    f32 fade;
    f32 fade_step;
    f32 angle;
    s32 faded;
    s32 i;
    s32 acc;
    f32 amount;

    func_00476320(turned, m);
    vu0_transpose3(turned, turned);
    step = 0.31415927f;
    func_0044D538(&D_00221270, texture);
    func_0044D2B8(&D_00221270, mode, 1, 1);
    switch (mode) {
    case 0:
    case 1:
    case 5:
    case 9:
        faded = color & 0xFF000000;
        break;
    default:
        faded = color & 0xFFFFFF;
        break;
    }
    pos = vu0_from_quad(vu0_pack(vu0_xy_zero(), vu0_pair_const(0x3F800000, 0x3F800000)));
    scroll = scroll - (f32)(s32)scroll + 7.0f;
    {
        s32 shade;

        place = vu0_to_quad(placed(pos, m, &acc));
        normal = unit(turned_by(pos, turned, &acc));
        sight = unit(vu0_sub_xyz(place, D_00229BC0));
        amount = facing(normal, sight, start, slope);
        amount = fmin_asm(amount, 1.0f);
        amount = amount < 0.0f ? 0.0f : amount;
        shade = func_00453C68(faded, color, amount);
        for (i = 0; i < 22; i++) {
            D_00221274.uvs[i].u = (f32)((i / 2) & 1);
            if ((i ^ 1) & 1) {
                D_00221270[i] = place;
                D_00221274.colors[i] = shade;
                D_00221274.uvs[i].v = scroll;
            }
        }
    }
    func_004FE1F0(spin, 0.62831855f);
    if (rings < 0) {
        fade_step = 0.0f;
        rings = -rings;
    } else {
        fade_step = 1.0f / (f32)rings;
    }
    fade = 0.0f;
    if (rings > 10) {
        rings = 10;
    }
    i = rings;
    angle = fade;
    if (i == 0) {
        return;
    }
again:
        {
            s32 left = i - 1;
            s32 shade;

            angle += step;
            fade += fade_step;
            pos = on_circle(pos, angle);
            shade = func_00453C68(color, faded, fade);
            scroll -= 1.0f;
            for (i = 1; i < 22; i += 2) {
                D_00221270[i] = placed(pos, m, &acc);
                normal = turned_by(pos, turned, &acc);
                normal = unit(normal);
                
                amount = facing3(normal, D_00221270[i], start, slope);
                amount = fmin_asm(amount, 1.0f);
                amount = amount < 0.0f ? 0.0f : amount;
                D_00221274.colors[i] = func_00453C68(faded, shade, amount);
                D_00221274.uvs[i].v = scroll;
                pos = vu0_turn_self(pos, spin);
            }
            func_0044D938(&D_00221270, 22, 1, 1);
            i = left;
        }
        if (i == 0) {
            return;
        }
        {
            s32 left = i - 1;
            s32 shade;

            angle += step;
            fade += fade_step;
            pos = on_circle(pos, angle);
            shade = func_00453C68(color, faded, fade);
            scroll -= 1.0f;
            for (i = 0; i < 22; i += 2) {
                D_00221270[i] = placed(pos, m, &acc);
                normal = turned_by(pos, turned, &acc);
                normal = unit(normal);
                
                amount = facing3(normal, D_00221270[i], start, slope);
                amount = fmin_asm(amount, 1.0f);
                amount = amount < 0.0f ? 0.0f : amount;
                D_00221274.colors[i] = func_00453C68(faded, shade, amount);
                D_00221274.uvs[i].v = scroll;
                pos = vu0_turn_self(pos, spin);
            }
            func_0044D938(&D_00221270, 22, 1, 1);
            i = left;
        }
        if (i != 0) {
        goto again;
    }
}
