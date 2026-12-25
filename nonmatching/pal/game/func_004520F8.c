/* cflags: @divpad -G16 -mvu0-use-vf0-vf6 */
/* PAL near miss. SIZE ours 3252 / disc 3268.
 * Check: python3 tools/check_func.py --version pal func_004520F8 nonmatching/pal/game/func_004520F8.c --diff */
#include "common.h"
#include "vu0.h"

/* How a ribbon looks: two layers, each with a blend, a texture and a texture coordinate that runs along. */
typedef struct {
    s32 steps;
    s32 blend;
    s32 texture;
    f32 stride;
    f32 offset;
    s32 period;
    s32 blend2;
    s32 texture2;
    f32 stride2;
    f32 offset2;
    s32 period2;
    u8 pad2C[0x40 - 0x2C];
    f32 width[2];
    f32 glow[2];
    f32 mix[2];
} Style;

/* A point the ribbon runs through. */
typedef struct {
    u32 color;
    u32 color2;
    u8 dark;
    u8 style;
    u8 count;
    u8 hidden;
    s32 steps;
    vu0_q position;
    u8 pad20[0x40 - 0x20];
} Node;

typedef struct {
    f32 u;
    f32 v;
} Uv;

extern vu0_q *D_00221370[2];
extern u32 *D_00221374[2];
extern Uv *D_L00_00222358[2];
extern vu0_q *D_0022137C[2];
extern Style D_003D03C8;
extern Style D_003D0428;
Style *D_0021ECD8[3] = { 0, &D_003D03C8, &D_003D0428 };
extern vu0_q D_00229CC0[];
extern s32 D_0021DE40[2];

extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044DFE0(void *, s32, s32, s32);
extern void func_0044E090(void *, s32, const void *, const void *, const void *, s32, s32);
extern s32 func_00451CF8(vu0_q *, Node *, s32, Style *);
extern u32 func_00454480(u32, u32, f32);
extern f32 func_00472EB8(f32, f32);

/* True for the blends in which a colour fades out by its brightness, not by its alpha. */
static __inline__ s32 keeps_alpha(s32 blend) {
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

/* The faded out form of a colour. */
static __inline__ u32 faded(u32 color, s32 alpha) {
    return alpha ? color & 0xFF000000 : color & 0xFFFFFF;
}

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q gap = vu0_sub_xyz(a, b);

    vu0_q root = vu0_sqrt_fence_x(vu0_sum_lo_xyz(vu0_mul(gap, gap), vu0_ones()), saved);

    saved[1] = root;
    return vec_x(root);
}

/* How many steps there are between two points; a negative number is a length per step in tenths. */
static __inline__ s32 steps_between(s32 steps, const vu0_q *from, const vu0_q *to) {
    if (steps < 0) {
        f32 length = (f32)steps * -0.1f;

        steps = distance(*to, *from) / length;
        if (steps > 0x40) {
            steps = 0x40;
        }
        if (steps < 3) {
            steps = 3;
        }
    }
    return steps;
}

/* Stores a pair of points on both sides of a point. */
static __inline__ void put_pair(vu0_q *out, const vu0_q *at, vu0_q side) {
    out[0] = vu0_add_xyz(*at, side);
    out[1] = vu0_sub_xyz(*at, side);
}

/* Draws a ribbon through a row of points. */
void func_004520F8(s32 unused, Node *nodes, s32 count, Style *style, f32 alpha) {
    vu0_q *path;
    s32 total, i;
    f32 u, u2, stride, stride2, mix, width;
    s32 alpha1, alpha2;
    f32 glow;
    vu0_q *points, *points2;
    u32 *colors, *colors2;
    Uv *texcoords, *texcoords2;
    Style *current;
    Node *node;
    vu0_q side;

    if (nodes->hidden != 0 || alpha < 0.01f) {
        return;
    }
    if (count == 0) {
        count = nodes->count;
    }
    path = D_0022137C[0];
    total = func_00451CF8(path, nodes, count, style);
    if (total < 2) {
        return;
    }
    if (total > 0x40) {
        return;
    }
    if (nodes->style != 0) {
        style = D_0021ECD8[nodes->style];
    }
    points = D_00221370[0];
    colors = D_00221374[0];
    texcoords = D_L00_00222358[0];
    points2 = points + 0x80;
    colors2 = colors + 0x80;
    texcoords2 = texcoords + 0x80;
    alpha1 = keeps_alpha(style->blend);
    alpha2 = keeps_alpha(style->blend2);
    stride = style->stride;
    u = stride < 0.0f ? 7.0f : -7.0f;
    if (style->period < 0) {
        s32 frames = (style->period * -5 + 2) / 6;

        u -= (f32)(D_0021DE40[0] % frames) / (f32)frames;
    } else if (style->period > 0) {
        s32 frames = (style->period * 5 + 2) / 6;

        u += (f32)(D_0021DE40[0] % frames) / (f32)frames;
    }
    u += style->offset;
    stride2 = style->stride2;
    u2 = stride2 < 0.0f ? 7.0f : -7.0f;
    if (style->period2 < 0) {
        s32 frames = (style->period2 * -5 + 2) / 6;

        u2 -= (f32)(D_0021DE40[0] % frames) / (f32)frames;
    } else if (style->period2 > 0) {
        s32 frames = (style->period2 * 5 + 2) / 6;

        u2 += (f32)(D_0021DE40[0] % frames) / (f32)frames;
    }
    u2 += style->offset2;
    current = style;
    node = nodes;
    mix = func_00472EB8(style->mix[0], style->mix[1]) * alpha;
    width = func_00472EB8(style->width[0], style->width[1]);
    glow = func_00472EB8(style->glow[0], style->glow[1]);

    if (alpha1) {
        if (node->dark) {
            colors[0] = node->color & 0xFF000000;
        } else {
            colors[0] = func_00454480(node->color & 0xFF000000, node->color, mix);
        }
    } else {
        if (node->dark) {
            colors[0] = node->color & 0xFFFFFF;
        } else {
            colors[0] = func_00454480(node->color & 0xFFFFFF, node->color, mix);
        }
    }
    colors[1] = colors[0];
    texcoords[0].u = u;
    texcoords[1].u = u;
    u += stride;
    if (u <= -8.0f || u >= 8.0f) {
        stride = 0.0f - stride;
        u += stride * 2.0f;
    }
    texcoords[0].v = 0.0f;
    texcoords[1].v = 1.0f;
    {
        vu0_q seen = vu0_sub_xyz(path[0], D_00229CC0[0]);
        vu0_q ahead = vu0_sub_xyz(path[1], path[0]);

        ahead = vu0_cross_xyz(ahead, seen, ahead);
        side = resized(ahead, width);
    }
    texcoords += 2;
    colors += 2;
    put_pair(points, path, side);
    points += 2;
    if (style->texture2 != 0x7C) {
        if (alpha2) {
            if (nodes->dark) {
                colors2[0] = nodes->color2 & 0xFF000000;
            } else {
                colors2[0] = func_00454480(nodes->color2 & 0xFF000000, nodes->color2, mix);
            }
        } else {
            if (nodes->dark) {
                colors2[0] = nodes->color2 & 0xFFFFFF;
            } else {
                colors2[0] = func_00454480(nodes->color2 & 0xFFFFFF, nodes->color2, mix);
            }
        }
        colors2[1] = colors2[0];
        texcoords2[0].u = u2;
        texcoords2[1].u = u2;
        u2 += stride2;
        if (u2 <= -8.0f || u2 >= 8.0f) {
            stride2 = 0.0f - stride2;
            u2 += stride2 * 2.0f;
        }
        texcoords2[0].v = 0.0f;
        texcoords2[1].v = 1.0f;
        side = vu0_scale_xyz(side, vu0_float_x(glow));
        texcoords2 += 2;
        colors2 += 2;
        put_pair(points2, path, side);
        points2 += 2;
    }
    path++;
    for (i = 0; i < count - 1; i++) {
        u32 ends[2];
        u32 ends2[2];
        s32 steps, first, last, j;
        f32 part;

        if (node->style != 0 && current != D_0021ECD8[node->style]) {
            current = D_0021ECD8[node->style];
            mix = func_00472EB8(current->mix[0], current->mix[1]) * alpha;
            width = func_00472EB8(current->width[0], current->width[1]);
            glow = func_00472EB8(current->glow[0], current->glow[1]);
        }
        if (alpha1) {
            ends[0] = func_00454480(node[0].color & 0xFF000000, node[0].color, mix);
            ends[1] = func_00454480(node[1].color & 0xFF000000, node[1].color, mix);
        } else {
            ends[0] = func_00454480(node[0].color & 0xFFFFFF, node[0].color, mix);
            ends[1] = func_00454480(node[1].color & 0xFFFFFF, node[1].color, mix);
        }
        if (style->texture2 != 0x7C) {
            if (alpha2) {
                ends2[0] = func_00454480(node[0].color2 & 0xFF000000, node[0].color2, mix);
                ends2[1] = func_00454480(node[1].color2 & 0xFF000000, node[1].color2, mix);
            } else {
                ends2[0] = func_00454480(node[0].color2 & 0xFFFFFF, node[0].color2, mix);
                ends2[1] = func_00454480(node[1].color2 & 0xFFFFFF, node[1].color2, mix);
            }
        }
        steps = steps_between(current->steps, &node[0].position, &node[1].position);
        first = node[0].steps ? node[0].steps + 1 : 1;
        last = node[1].steps ? steps - node[1].steps : steps;
        part = 1.0f / (f32)(last - first);
        for (j = first; j < last; j++) {
            vu0_q side;

            colors[1] = colors[0] = func_00454480(ends[0], ends[1], (f32)(j - first + 1) * part);
            texcoords[0].u = u;
            texcoords[1].u = u;
            u += stride;
            if (u <= -8.0f || u >= 8.0f) {
                stride = 0.0f - stride;
                u += stride * 2.0f;
            }
            texcoords[0].v = 0.0f;
            texcoords[1].v = 1.0f;
            {
                vu0_q seen = vu0_sub_xyz(path[0], D_00229CC0[0]);
                vu0_q ahead = vu0_sub_xyz(path[1], path[-1]);

                ahead = vu0_cross_xyz(ahead, seen, ahead);
                side = resized(ahead, width);
            }
            texcoords += 2;
            colors += 2;
            put_pair(points, path, side);
            points += 2;
            if (style->texture2 != 0x7C) {
                colors2[1] = colors2[0] = func_00454480(ends2[0], ends2[1], (f32)(j - first + 1) * part);
                texcoords2[0].u = u2;
                texcoords2[1].u = u2;
                u2 += stride2;
                if (u2 <= -8.0f || u2 >= 8.0f) {
                    stride2 = 0.0f - stride2;
                    u2 += stride2 * 2.0f;
                }
                texcoords2[0].v = 0.0f;
                texcoords2[1].v = 1.0f;
                side = vu0_scale_xyz(side, vu0_float_x(glow));
                texcoords2 += 2;
                colors2 += 2;
                put_pair(points2, path, side);
                points2 += 2;
            }
            path++;
        }
        if (node[1].dark) {
            if (alpha1) {
                colors[-2] = node[1].color & 0xFF000000;
                colors[-1] = node[1].color & 0xFF000000;
            } else {
                colors[-2] = node[1].color & 0xFFFFFF;
                colors[-1] = node[1].color & 0xFFFFFF;
            }
            if (style->texture2 != 0x7C) {
                if (alpha2) {
                    colors2[-2] = node[1].color2 & 0xFF000000;
                    colors2[-1] = node[1].color2 & 0xFF000000;
                } else {
                    colors2[-2] = node[1].color2 & 0xFFFFFF;
                    colors2[-1] = node[1].color2 & 0xFFFFFF;
                }
            }
        }
        node++;
    }
    func_0044D960(D_00221370, style->blend, 1, 1);
    func_0044DBE0(D_00221370, style->texture);
    func_0044DFE0(D_00221370, total * 2, 1, 1);
    if (style->texture2 != 0x7C) {
        func_0044D960(D_00221370, style->blend2, 1, 1);
        func_0044DBE0(D_00221370, style->texture2);
        func_0044E090(D_00221370, total * 2, D_00221370[0] + 0x80, D_00221374[0] + 0x80, D_L00_00222358[0] + 0x80, 1, 1);
    }
}
