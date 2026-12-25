/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q f0, f10, f20;
    s32 f30;
    u8 pad34[8];
    u16 f3C, f3E;
    s16 f40;
    f32 f44;
} Query;

typedef struct {
    u16 f0, f2, f4, f6;
} Link;

typedef struct {
    s32 f0;
    u16 f4;
    s16 f6;
    u8 pad8[0x18];
} Region;

typedef struct {
    u8 pad0[0x3018];
    Region *f3018;
    s32 f301C;
    Link *f3020;
} Graph;

extern Graph *nav_graph;
extern vu0_q *level_splines[];
extern f32 spline_segment_crossing_fraction(vu0_q, vu0_q, s32, s32);
extern s32 func_0048EA40(s32);
extern void func_0048EA78(s32, vu0_q *);
extern s32 func_0048EAC0(s32);
extern s32 func_0048EB10(s32);
extern s32 func_0048EB48(s32);
extern u16 func_0048EC60(vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Picks the next point on the way through the regions of the path graph; returns 0. */
s32 nav_path_pick_next_point(Query *path) {
    u16 from, to;
    s32 i;
    Region *region;
    Link *link;

    if (nav_graph == NULL) {
        path->f0 = path->f20;
        return 0;
    }
    from = func_0048EC60(&path->f10);
    to = func_0048EC60(&path->f20);
    path->f30 = 0;
    if (func_0048EA40(from) & 1) {
        path->f30 = 2;
    }
    if (path->f40 != -1) {
        { vu0_q **table = level_splines; path->f0 = table[func_0048EAC0(from)][path->f40 + 1]; }
    } else if (from == to) {
        path->f0 = path->f20;
    } else if (path->f3E == to) {
        path->f0 = path->f20;
    } else {
        vu0_q point;

        func_0048EA78(path->f3E, &point);
        path->f0 = point;
    }
    if (func_0048EB10(path->f3C) == 0x100) {
    region = &nav_graph->f3018[from];
    link = &nav_graph->f3020[region->f4];
    for (i = 0; i < region->f6; i++, link++) {
        if (link->f0 == path->f3E && link->f2 == path->f3C) {
            if (link->f6 & 0x100) {
                path->f30 = 4;
            } else if (link->f6 & 0x200) {
                    f32 t = spline_segment_crossing_fraction(path->f10, path->f0, func_0048EB48(path->f3C), 0);

                    if (0.0f <= t) {
                        vu0_q base = path->f10;
                        vu0_q step = vu0_sub_xyz(path->f0, base);

                        if (t * t * length2(step) < path->f44 * path->f44) {
                            path->f30 = 1;
                            step = vu0_scale_xyz(step, vu0_float_x(t));
                            path->f0 = vu0_add_xyz(step, path->f10);
                            step = unit_of(step);
                            step = vu0_add_xyz(step, path->f0);
                            path->f0 = step;
                        }
                    }
            }
            break;
        }
    }
    }
    return 0;
}
