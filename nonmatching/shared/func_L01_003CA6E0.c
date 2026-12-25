/* Not matching yet: SIZE ours 1684 / disc 1700 (tools/try_func.py func_L01_003CA6E0 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    union {
        vu0_q position;
        f32 lane[4];
    } point;
    vu0_q next;
} Path;


typedef struct {
    u8 pad00[0x10];
    Path *path;
} Route;

typedef struct {
    u8 pad00[0x100];
    Route *route;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    f32 u, v;
} Coord;

extern vu0_q *D_00222B10;
extern s32 *D_00222B14;
extern struct { Coord *value; } D_00222B18;
extern s32 D_00222B28[2];
extern vu0_q D_002301C0;
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D9E8(void *, s32, vu0_q *, s32 *, Coord *, s32, s32);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_L01_0055AAA8(void *, vu0_q, vu0_q, f32, f32);

static __inline__ void raise(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

static __inline__ f32 camera_distance(const vu0_q *place) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(*place, D_002301C0);

    offset = vu0_mul(offset, offset);
    saved[0] = vu0_reduce_xyz(offset, vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The path seen from its point i: only point is meant. */
static __inline__ Path *point_of(Path *path, s32 i) {
    return (Path *)((i * 16) + (s32)path);
}

/* Does the piece go on: is there another point, room for it, and is it in sight? */
static __inline__ s32 goes_on(Path *path, s32 i, s32 n, f32 phase, f32 length) {
    return i < path->count - 1 && n < 0x30 && phase + vec_w(point_of(path, i)->point.position) < length * 16.0f
        && func_L01_0055AAA8(D_00222B28, point_of(path, i)->point.position, point_of(path, i)->next, 80.0f, 0.5f) != -1;
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Draws a glowing tube of three sides along a path, from one colour to the other, in pieces of at most 24 points. */
void func_L01_003CA6E0(Moby *moby, vu0_q side, s32 texture, s32 color, s32 color_end, s32 mode, f32 lift, f32 length, f32 scroll, f32 width, f32 fade_start, f32 fade_end) {
    Path *path = moby->vars->route->path;
    f32 phase;
    s32 i, n, first;

    if (path == 0) {
        return;
    }
    phase = 0.0f;
    func_0044D538(&D_00222B10, texture);
    func_0044D2B8(&D_00222B10, mode, 1, 1);
    for (i = 0; i < path->count - 1;) {
        phase -= trunc_float_asm(phase);
        first = 1;
        n = 0;
        while ((u8)goes_on(path, i, n, phase, length)) {
            s32 next = i + 1;
            s32 at = next;
            s32 before, after;
            vu0_q along, normal, out, up;
            f32 size, v, t, away;
            s32 c;

            if (first) at = i;
            if (!first) {
                phase += point_of(path, i)->point.lane[3];
            }
            before = at - 1 > -1 ? at - 1 : 0;
            after = at + 1 < path->count - 1 ? at + 1 : path->count - 1;
            along = vu0_sub_xyz(point_of(path, after)->point.position, point_of(path, before)->point.position);
            normal = unit_of(vu0_cross_xyz(along, side, along));
            size = 0.0f;
            if (at != path->count - 1 && at != 0) {
                size = width;
            }
            out = vu0_scale_xyz(side, vu0_float_x(size));
            D_00222B10[n] = (D_00222B10[n + 0x61] = vu0_add_xyz(point_of(path, at)->point.position, out), D_00222B10[n + 0x61]);
            normal = vu0_scale_xyz(normal, vu0_float_x(size));
            D_00222B10[n + 1] = (D_00222B10[n + 0x30] = vu0_add_xyz(point_of(path, at)->point.position, normal), D_00222B10[n + 0x30]);
            D_00222B10[n + 0x31] = (D_00222B10[n + 0x60] = vu0_sub_xyz(point_of(path, at)->point.position, normal), D_00222B10[n + 0x60]);
            if (at != path->count - 1 || at != 0) {
                up = vu0_load_x(lift);
                raise(&D_00222B10[n], up);
                raise(&D_00222B10[n + 0x30], up);
                raise(&D_00222B10[n + 0x60], up);
                raise(&D_00222B10[n + 1], up);
                raise(&D_00222B10[n + 0x31], up);
                raise(&D_00222B10[n + 0x61], up);
            }
            v = phase / length - 8.0f + scroll;
            D_00222B18.value[n].u = 0.0f;
            D_00222B18.value[n + 1].u = D_00222B18.value[n + 0x30].u = 0.333f;
            D_00222B18.value[n + 0x31].u = D_00222B18.value[n + 0x60].u = 0.666f;
            D_00222B18.value[n + 0x61].u = 1.0f;
            D_00222B18.value[n].v = D_00222B18.value[n + 0x30].v = D_00222B18.value[n + 0x60].v = D_00222B18.value[n + 1].v = D_00222B18.value[n + 0x31].v = D_00222B18.value[n + 0x61].v = v;
            t = ((f32)i / (f32)(path->count - 1) - fade_start) / (fade_end - fade_start);
            t = t > 1.0f ? 1.0f : t;
            t = t < 0.0f ? 0.0f : t;
            c = func_00453C68(color, color_end, t);
            away = camera_distance(&point_of(path, at)->point.position);
            if (away > 4096.0f) {
                away = (sqrt_asm(away) - 64.0f) * 0.0625f;
                c = func_00453C68(c, c & 0xFFFFFF, away > 1.0f ? 1.0f : away);
            }
            D_00222B14[n] = D_00222B14[n + 0x30] = D_00222B14[n + 0x60] = D_00222B14[n + 1] = D_00222B14[n + 0x31] = D_00222B14[n + 0x61] = c;
            n += 2;
            if (first) {
                first = 0;
            } else {
                i++;
            }
        }
        if (first) {
            i++;
            phase += point_of(path, i)->point.lane[3];
        } else {
            func_0044D9E8(&D_00222B10, n, D_00222B10, D_00222B14, D_00222B18.value, 1, 1);
            func_0044D9E8(&D_00222B10, n, D_00222B10 + 0x30, D_00222B14 + 0x30, D_00222B18.value + 0x30, 1, 1);
            func_0044D9E8(&D_00222B10, n, D_00222B10 + 0x60, D_00222B14 + 0x60, D_00222B18.value + 0x60, 1, 1);
        }
    }
}
