/* Not matching yet: SIZE ours 1532 / disc 1544 (tools/try_func.py func_004295E0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    s32 color[4];
    f32 uv[8];
    u64 f70;
    u64 f78;
    u64 f80;
    u64 f88;
} Quad;

extern s32 D_00221270;
extern vu0_q D_00229BC0[];

extern u64 func_00448F98(s32, s32);
extern void func_004295B8(vu0_q *, s32);
extern void func_004FB980(Quad *);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The same, with the place of the result known before the copy. */
static __inline__ vu0_q unit_first(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The cross product a x b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The frame of a piece of the ribbon: along its direction, with its second row toward the eye, at the point from. */
static __inline__ void make_frame(vu0_q *m, vu0_q from, vu0_q to) {
    vu0_q eye = D_00229BC0[0], at = from;
    vu0_q along, side;


    along = unit_first(vu0_sub_xyz(to, at));
    side = unit_first(cross(along, vu0_sub_xyz(eye, at)));
    m[0] = along;
    m[1] = cross(side, along);
    m[2] = side;
    m[3] = at;
}

/* Moves the corner *v from the frame m into the world. ACC is carried by the helper's own stack slot, where the
 * result goes too. */
static __inline__ void place(vu0_q *v, const vu0_q *m) {
    vu0_q saved[1], a = *v, r;

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=m"(saved[0]) : "j"(m[0]), "j"(a));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=m"(saved[0]) : "m"(saved[0]), "j"(m[1]), "j"(a));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=m"(saved[0]) : "m"(saved[0]), "j"(m[2]), "j"(a));
    __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "m"(saved[0]), "j"(m[3]), "j"(a));
    saved[0] = r;
    *v = r;
}

/* Stores a corner and the one on the other side of the ribbon. */
static __inline__ void corners(vu0_q *a, vu0_q *b, const vu0_q *edge, vu0_q k) {
    vu0_q v = *edge, r;

    __asm__("vmulx.xyz %0, %0, %1x" : "=j"(r) : "j"(k), "0"(v));
    *b = r;
    *a = v;
}

/* Draws an electric arc through a list of points as two ribbons that face the camera: a narrow bright core and a wide
 * glow with a scrolling texture. */
void func_004295E0(s32 unused, s32 alpha, vu0_q *points, s32 count) {
    Quad core, glow;
    vu0_q m[4];
    vu0_q low, high;
    vu0_q none;
    vu0_q minus = vu0_const_x(0xBF800000);
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    for (n = 3; n != -1; n--) {
    }
    core.f78 = func_00448F98(0x2B, 1);
    core.f70 = 0;
    core.f80 = 0x0000FF9000000260L;
    core.f88 = ((u64)alpha << 32) | 0x68;
    core.color[1] = 0x7FFFFFFF;
    core.color[0] = 0x7FFFFFFF;
    glow.f78 = func_00448F98(0x2B, 1);
    glow.f70 = 0;
    glow.f80 = 0x0000FF9000000260L;
    glow.f88 = ((u64)(alpha / 3) << 32) | 0x68;
    none = vu0_pair_const_q(0, 0);
    low = vu0_join(none, vu0_pair_const_q(0x3D23D70A, 0x3F800000));
    high = vu0_join(none, vu0_pair_const_q(0x3E23D70A, 0x3F800000));
    core.color[1] = 0x80FF0000;
    glow.color[0] = 0x80FF0000;
    func_004295B8(points, count);
    func_004FB980(&core);
    func_004FB980(&glow);
    core.uv[0] = 0.0f;
    core.uv[1] = 0.0f;
    core.uv[2] = 0.0f;
    core.uv[3] = 1.0f;
    core.uv[4] = 1.0f;
    core.uv[5] = 0.0f;
    core.uv[6] = 1.0f;
    core.uv[7] = 1.0f;
    glow.uv[0] = 0.0f;
    glow.uv[1] = 0.0f;
    glow.uv[2] = 0.0f;
    glow.uv[3] = 1.0f;
    glow.uv[4] = 0.33f;
    glow.uv[5] = 0.0f;
    glow.uv[6] = 0.33f;
    glow.uv[7] = 1.0f;
    make_frame(m, points[0], points[1]);
    corners(&core.v[0], &core.v[1], &low, minus);
    place(&core.v[0], m);
    place(&core.v[1], m);
    corners(&glow.v[0], &glow.v[1], &high, minus);
    place(&glow.v[0], m);
    place(&glow.v[1], m);
    for (i = 1; i < count - 1; i++) {
        f32 step, u, end;

        corners(&core.v[2], &core.v[3], &low, minus);
        corners(&glow.v[2], &glow.v[3], &high, minus);
        make_frame(m, points[i], points[i + 1]);
        place(&core.v[2], m);
        place(&core.v[3], m);
        place(&glow.v[2], m);
        step = 0.33f;
        place(&glow.v[3], m);
        core.color[3] = 0x7F7F7F7F;
        core.color[2] = 0x7F7F7F7F;
        glow.color[3] = 0x80FF0000;
        glow.color[2] = 0x80FF0000;
        func_0044DB58(&D_00221270, &core, 0, 0);
        func_0044DB58(&D_00221270, &glow, 0, 0);
        u = i * step;
        end = u + step;
        if (u >= 1.0f) {
            u -= 1.0f;
            end -= 1.0f;
        }
        glow.uv[0] = u;
        glow.uv[4] = end;
        glow.uv[2] = u;
        glow.uv[6] = end;
        core.v[0] = core.v[2];
        core.v[1] = core.v[3];
        glow.v[0] = glow.v[2];
        glow.v[1] = glow.v[3];
    }
}
