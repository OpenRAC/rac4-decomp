/* cflags: -G16 -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 steps;
    u8 pad4[0x38];
    f32 jitter;
} Style;

typedef struct {
    u8 pad0[9];
    u8 style;
    u8 padA[2];
    s32 gap;
    vu0_q position;
    vu0_q handle;
    vu0_q f30;
} RibbonPathPoint;

typedef struct {
    u8 pad0[0x410];
    f32 sines[65];
    f32 cosines[65];
} Tables;

extern Style D_003D03C8;
extern Style D_003D0428;
Style *ribbon_style_table[3] = {0, &D_003D03C8, &D_003D0428};
extern Tables *D_0022127C;
extern f32 ribbon_quarter_cosines[65];
extern f32 ribbon_quarter_sines[65];
extern void copy_aligned(void *, const void *, u32);
extern s32 random_next_int(void);

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q delta = vu0_sub_xyz(b, a);

    return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(vu0_mul(delta, delta)), saved));
}

/* Returns *b minus *a. */
static __inline__ vu0_q before_at(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*b, *a);
}
/* Appends a point to the path and returns the new total. */
static __inline__ s32 add_place(vu0_q **place, const vu0_q *point, s32 total) {
    *(*place)++ = *point;
    return total + 1;
}
/* The number of steps between two points: the style's own, or one for so much way when it is negative, from 3 to 64. */
static __inline__ s32 steps_of(Style *style, RibbonPathPoint *point) {
    s32 own = style->steps;
    s32 steps;

    if (own < 0) {
        f32 way = own * -0.1f;
        s32 low;

        steps = distance(point[0].position, point[1].position) / way;
        low = 3;
        if (steps > 64) {
            steps = 64;
        }
        if (steps < 3) {
            steps = low;
        }
        low = 0; /* FAKEMATCH: a dead store, deleted by the flow pass: with one store only the loop pass moves the 3 out of the caller's loop */
    } else {
        steps = own;
    }
    return steps;
}

/* Returns the control point reach behind pos. */
static __inline__ vu0_q handle_before(vu0_q reach, vu0_q pos) {
    return vu0_sub_xyz(pos, reach);
}

/* Returns the control point reach ahead of pos. */
static __inline__ vu0_q handle_after(vu0_q reach, vu0_q pos) {
    return vu0_add_xyz(pos, reach);
}

/* Loads the table value for an angle index into z. */
static __inline__ vu0_q sine_z(f32 *table, s16 angle) {
    return vu0_load_z(table[angle & 0x3F]);
}

/* Returns the table value for an angle index of 64 per turn. */
static __inline__ f32 sine(f32 *table, s16 angle) {
    return table[angle & 0x3F];
}

/* Returns a random unit direction built from the sine and cosine tables. */
static __inline__ vu0_q direction(f32 *sines, f32 *cosines) {
    s8 a = random_next_int() & 0x3F;
    s8 b = random_next_int() & 0x3F;
    f32 x = sine(sines, b) * sine(sines, a);
    f32 y = sine(cosines, b) * sine(sines, a);

    return vu0_join(vu0_quad_xy(x, y), sine_z(cosines, a));
}

/* Adds v to *sum. */
static __inline__ void add_to(vu0_q *sum, vu0_q v) {
    *sum = vu0_add_xyz(*sum, v);
}

/* Returns the following point. */
static __inline__ RibbonPathPoint *next_point(RibbonPathPoint *point) {
    return point + 1;
}

/* Lays a smooth line through a row of points and shakes it as its style asks; returns the number of steps in it. */
s32 ribbon_build_path(vu0_q *path, RibbonPathPoint *point, s32 count, Style *style) {
    vu0_q handles[2];
    f32 *sines = D_0022127C->sines;
    f32 *cosines = D_0022127C->cosines;
    vu0_q *place;
    s32 total;
    s32 i, k;

    copy_aligned(sines, ribbon_quarter_cosines, 0x104);
    copy_aligned(cosines, ribbon_quarter_sines, 0x104);
    total = 0;
    if (point->gap == 0) {
        *path = point->position;
        place = path + 1;
        total = 1;
    } else {
        place = path;
    }
    for (i = 0; i < count - 1; i++, point = next_point(point)) {
        s32 steps, start, end, last;
        f32 step;
        vu0_q a, b, c, shake;
        vu0_q out_;
        s32 n;

        for (n = 1; n != -1; n--) { /* the disc has this empty loop */
        }
        if (point->style != 0) {
            style = ribbon_style_table[point->style];
        }
        steps = steps_of(style, point);
        if (i == 0) {
            handles[0] = handle_before(point->handle, point->position);
        } else {
            handles[0] = handle_after(point->handle, point->position);
        }
        handles[1] = handle_before(point[1].handle, point[1].position);
        shake = vu0_load_x(style->jitter);
        out_ = before_at(&point->position, &handles[0]);
        a = vu0_sub_xyz(handles[1], point[1].position);
        a = vu0_sub_xyz(a, out_);
        b = vu0_sub_xyz(out_, a);
        c = vu0_sub_xyz(point[1].position, handles[0]);
        start = 1;
        if (point->gap != 0) {
            start = point->gap;
        }
        if (point[1].gap != 0) {
            last = steps - 1;
            end = steps - point[1].gap + 1;
        } else {
            end = steps - 1;
            last = end;
        }
        step = 1.0f / last;
        for (k = start; k < end; k++) {
            f32 u = k * step;
            f32 uu = u * u;
            f32 uuu = uu * u;
            vu0_q spot = vu0_scale_xyz(a, vu0_float_x(uuu));

            spot = vu0_add_xyz(spot, vu0_scale_xyz(b, vu0_float_x(uu)));
            spot = vu0_add_xyz(spot, vu0_scale_xyz(c, vu0_float_x(u)));
            spot = vu0_add_xyz(spot, point->position);
            *place = spot;
            if (style->jitter > 0.0f) {
                vu0_q aside = direction(sines, cosines);

                aside = vu0_scale_xyz(aside, shake);
                add_to(place, aside);
            }
            place++;
            total++;
        }
        if (point[1].gap == 0) {
            total = add_place(&place, &point[1].position, total);
        }
    }
    if (point->gap == 0) {
        total++;
        place[0] = vu0_sub_xyz(place[-1], place[-2]);
        place[0] = vu0_add_xyz(place[0], place[-1]);
    }
    return total - 1;
}
