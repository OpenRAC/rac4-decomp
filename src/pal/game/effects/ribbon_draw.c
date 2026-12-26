/* cflags: -G16 -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 blend;
    s32 texture;
    f32 uv_step;
    f32 offset;
    s32 period;
} Layer;

typedef struct {
    s32 steps;
    Layer layers[2];
    u8 pad2C[0x40 - 0x2C];
    f32 width[2];
    f32 ratio[2];
    f32 fade[2];
} RibbonStyle;

typedef struct {
    s32 color[2];
    u8 end;
    u8 style;
    u8 count;
    u8 hidden;
    s32 gap;
    vu0_q position;
    vu0_q handle;
    vu0_q spin;
} RibbonPoint;

typedef struct {
    f32 u0, v0, u1, v1;
} Pair;

extern RibbonStyle D_003D03C8;
extern RibbonStyle D_003D0428;
extern vu0_q *D_00221370;
extern s32 *ribbon_strip_colors;
extern Pair *ribbon_strip_uvs;
extern vu0_q *D_0022137C;
extern vu0_q camera_position[];
extern s32 game_frame_count;
RibbonStyle *ribbon_style_table[3] = {0, &D_003D03C8, &D_003D0428};
extern s32 ribbon_build_path(vu0_q *, RibbonPoint *, s32, RibbonStyle *);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);

/* Whether a blend mode fades by its colour (1) or by its alpha (0). */
static __inline__ s32 fades_colour(s32 blend) {
    switch (blend) {
    case 0:
    case 1:
    case 5:
    case 6:
    case 7:
    case 9:
        return 1;
    case 2:
    case 3:
    case 4:
    case 8:
    case 10:
        return 0;
    }
    return 0;
}

/* Where the picture of a layer starts: it scrolls with the clock. The periods are in 60 Hz frames. */
#define START_OF(u, step, period)                        \
    u = -7.0f;                                           \
    if (step < 0.0f) {                                   \
        u = 7.0f;                                        \
    }                                                    \
    if (period < 0) {                                    \
        u -= (f32)(D_0021DE40 % ((period * -5 + 2) / 6)) / (f32)((period * -5 + 2) / 6); \
    } else if (period > 0) {                             \
        u += (f32)(D_0021DE40 % ((period * 5 + 2) / 6)) / (f32)((period * 5 + 2) / 6);   \
    }

/* The place of the picture at two points, then a step on; it turns round at 8. */
#define NEXT_PAIR(out, u, step)            \
    out->u0 = u;                           \
    out->u1 = u;                           \
    u += step;                             \
    if (u <= -8.0f || u >= 8.0f) {         \
        step = 0.0f - step;                \
        u += step + step;                  \
    }                                      \
    out->v0 = 0.0f;                        \
    out->v1 = 1.0f

/* Steps of a vector: a worker over addresses and a front over values. The loop of the ribbon writes the header's own steps out: with the
 * fronts there gcse counts more insns, its table grows and the spill slots change. */
static __inline__ void take_from(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q less(vu0_q a, vu0_q b) {
    vu0_q r;

    take_from(&r, &a, &b);
    return r;
}

static __inline__ void add_to(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q plus(vu0_q a, vu0_q b) {
    vu0_q r;

    add_to(&r, &a, &b);
    return r;
}

static __inline__ void scale_to(vu0_q *r, const vu0_q *v, const vu0_q *s) {
    *r = vu0_scale_xyz(*v, *s);
}

static __inline__ vu0_q times(vu0_q v, vu0_q s) {
    vu0_q r;

    scale_to(&r, &v, &s);
    return r;
}

/* The two edges of the ribbon beside a place. */
static __inline__ void put_pair(vu0_q *out, const vu0_q *at, vu0_q side) {
    out[0] = plus(*at, side);
    out[1] = less(*at, side);
}

/* The length of the way between two places. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = less(b, a);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* A vector times a number. */
#define scaled(v, scale) times(v, vu0_load_x_spilled(scale))

/* A vector at another length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* A colour between its masked part and itself. */
static __inline__ s32 faded(s32 color, s32 mask, f32 amount) {
    return color_mix_pal(color & mask, color, amount);
}

/* Draws a ribbon through a row of points, in one or two layers. */
void ribbon_draw(void *unused, RibbonPoint *points, s32 count, RibbonStyle *style, f32 fade_scale) {
    s32 total;
    vu0_q *spots;
    f32 step, step2, u, u2;
    f32 fade, width;
    s32 mode, mode2;
    f32 ratio;
    vu0_q *out, *out2;
    s32 *colors, *colors2;
    Pair *uv, *uv2;
    RibbonPoint *point;
    RibbonStyle *current;
    vu0_q along, view, side;

    if (points->hidden != 0) {
        return;
    }
    if (fade_scale < 0.01f) {
        return;
    }
    if (count == 0) {
        count = points->count;
    }
    spots = D_0022137C;
    total = ribbon_build_path(spots, points, count, style);
    if (total < 2) {
        return;
    }
    if (total > 0x40) {
        return;
    }
    if (points->style != 0) {
        style = ribbon_style_table[points->style];
    }
    out = D_00221370;
    colors = ribbon_strip_colors;
    out2 = out + 0x80;
    colors2 = colors + 0x80;
    uv = ribbon_strip_uvs;
    uv2 = uv + 0x40;
    mode = fades_colour(style->layers[0].blend);
    mode2 = fades_colour(style->layers[1].blend);
    step = style->layers[0].uv_step;
    START_OF(u, step, style->layers[0].period);
    u += style->layers[0].offset;
    step2 = style->layers[1].uv_step;
    START_OF(u2, step2, style->layers[1].period);
    u2 += style->layers[1].offset;
    point = points;
    current = style;
    fade = rand_range_pal(style->fade[0], style->fade[1]) * fade_scale;
    width = rand_range_pal(style->width[0], style->width[1]);
    ratio = rand_range_pal(style->ratio[0], style->ratio[1]);
    if (mode != 0) {
        if (point->end != 0) {
            colors[0] = point->color[0] & 0xFF000000;
        } else {
            colors[0] = faded(point->color[0], 0xFF000000, fade);
        }
    } else {
        if (point->end != 0) {
            colors[0] = point->color[0] & 0xFFFFFF;
        } else {
            colors[0] = faded(point->color[0], 0xFFFFFF, fade);
        }
    }
    colors[1] = colors[0];
    NEXT_PAIR(uv, u, step);
    {
        vu0_q v;

        along = less(spots[1], spots[0]);
        view = less(spots[0], camera_position[0]);
        along = vu0_cross_xyz(along, view, along);
        v = along;
        v = resized(v, width);
        uv++;
        side = v;
        colors += 2;
        along = side;
        v = plus(*spots, along);
        out[0] = v;
        v = less(*spots, along);
        out[1] = v;
    }
    out += 2;
    if (style->layers[1].texture != 0x7C) {
        if (mode2 != 0) {
            if (points->end != 0) {
                colors2[0] = points->color[1] & 0xFF000000;
            } else {
                colors2[0] = faded(points->color[1], 0xFF000000, fade);
            }
        } else {
            if (points->end != 0) {
                colors2[0] = points->color[1] & 0xFFFFFF;
            } else {
                colors2[0] = faded(points->color[1], 0xFFFFFF, fade);
            }
        }
        colors2[1] = colors2[0];
        NEXT_PAIR(uv2, u2, step2);
        along = scaled(side, ratio);
        uv2++;
        colors2 += 2;
        put_pair(out2, spots, along);
        out2 += 2;
    }
    {
    s32 i;
    vu0_q *at = spots + 1;

    for (i = 0; i < count - 1; i++) {
        s32 ends[2], ends2[2];
        s32 steps, first, stop, j;
        f32 part;
        vu0_q cross, v;

        if (point->style != 0) {
            RibbonStyle *next = ribbon_style_table[point->style];

            if (current != next) {
                current = next;
                fade = rand_range_pal(current->fade[0], current->fade[1]) * fade_scale;
                width = rand_range_pal(current->width[0], current->width[1]);
                ratio = rand_range_pal(current->ratio[0], current->ratio[1]);
            }
        }
        if (mode != 0) {
            ends[0] = color_mix_pal(point[0].color[0] & 0xFF000000, point[0].color[0], fade);
            ends[1] = color_mix_pal(point[1].color[0] & 0xFF000000, point[1].color[0], fade);
        } else {
            ends[0] = color_mix_pal(point[0].color[0] & 0xFFFFFF, point[0].color[0], fade);
            ends[1] = color_mix_pal(point[1].color[0] & 0xFFFFFF, point[1].color[0], fade);
        }
        if (style->layers[1].texture != 0x7C) {
            if (mode2 != 0) {
                ends2[0] = color_mix_pal(point[0].color[1] & 0xFF000000, point[0].color[1], fade);
                ends2[1] = color_mix_pal(point[1].color[1] & 0xFF000000, point[1].color[1], fade);
            } else {
                ends2[0] = color_mix_pal(point[0].color[1] & 0xFFFFFF, point[0].color[1], fade);
                ends2[1] = color_mix_pal(point[1].color[1] & 0xFFFFFF, point[1].color[1], fade);
            }
        }
        if (current->steps < 0) {
            f32 gap = (f32)current->steps * -0.1f;

            steps = (s32)(distance(point[0].position, point[1].position) / gap);
            if (steps > 0x40) {
                steps = 0x40;
            }
            if (steps < 3) {
                steps = 3;
            }
        } else {
            steps = current->steps;
        }
        first = point[0].gap ? point[0].gap + 1 : 1;
        stop = point[1].gap ? steps - point[1].gap : steps;
        part = 1.0f / (f32)(stop - first);
        for (j = first; j < stop; j++) {
            s32 color = color_mix_pal(ends[0], ends[1], (f32)(j - first + 1) * part);

            colors[0] = color;
            colors[1] = color;
            NEXT_PAIR(uv, u, step);
            along = at[1];
            view = at[0];
            along = vu0_sub_xyz(along, at[-1]);
            view = vu0_sub_xyz(view, camera_position[0]);
            along = vu0_cross_at_once(view, along);
            v = along;
            v = resized(v, width);
            colors += 2;
            cross = v;
            uv++;
            along = cross;
            v = vu0_add_xyz(*at, along);
            out[0] = v;
            v = vu0_sub_xyz(*at, along);
            out[1] = v;
            out += 2;
            if (style->layers[1].texture != 0x7C) {
                color = color_mix_pal(ends2[0], ends2[1], (f32)(j - first + 1) * part);
                colors2[0] = color;
                colors2[1] = color;
                NEXT_PAIR(uv2, u2, step2);
                along = scaled(cross, ratio);
                out2[0] = vu0_add_xyz(*at, along);
                out2[1] = vu0_sub_xyz(*at, along);
                out2 += 2;
                colors2 += 2;
                uv2++;
            }
            at++;
        }
        if (point[1].end != 0) {
            if (mode != 0) {
                colors[-2] = point[1].color[0] & 0xFF000000;
                colors[-1] = point[1].color[0] & 0xFF000000;
            } else {
                colors[-2] = point[1].color[0] & 0xFFFFFF;
                colors[-1] = point[1].color[0] & 0xFFFFFF;
            }
            if (style->layers[1].texture != 0x7C) {
                if (mode2 != 0) {
                    colors2[-2] = point[1].color[1] & 0xFF000000;
                    colors2[-1] = point[1].color[1] & 0xFF000000;
                } else {
                    colors2[-2] = point[1].color[1] & 0xFFFFFF;
                    colors2[-1] = point[1].color[1] & 0xFFFFFF;
                }
            }
        }
        point++;
    }
    }
    gs_set_blend_mode(&D_00221370, style->layers[0].blend, 1, 1);
    gs_set_texture_pal(&D_00221370, style->layers[0].texture);
    draw_buffers_submit(&D_00221370, total * 2, 1, 1);
    if (style->layers[1].texture != 0x7C) {
        gs_set_blend_mode(&D_00221370, style->layers[1].blend, 1, 1);
        gs_set_texture_pal(&D_00221370, style->layers[1].texture);
        draw_arrays_submit(&D_00221370, total * 2, D_00221370 + 0x80, ribbon_strip_colors + 0x80, ribbon_strip_uvs + 0x40, 1, 1);
    }
}
