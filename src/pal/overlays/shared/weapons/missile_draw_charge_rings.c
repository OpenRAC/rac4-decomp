/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 color;
    u8 pad04[0x28];
} Ring;

typedef struct {
    u8 pad00[0x12];
    s16 time;
    u8 pad14[8];
    s32 color;
    u8 pad20[0x30];
    f32 size;
    u8 seen[4];
    void *owner;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 current_view;
extern s32 game_frame_count;
extern vu0_q *D_L00_00222350;
extern s32 *D_L00_00222354;
extern void *D_L00_00222358;
extern s32 D_00221388;
extern vu0_q D_L00_0022CAC0;
extern Ring D_L01_003ABB70[];
extern Ring D_L01_003ABBF8[];
extern vu0_q unit_square_corners_pal[];
extern u8 strip_texcoord_sets_pal[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void missile_draw(Moby *);
extern void draw_glow_tube(void *, vu0_q *, Ring *, s32, s32, f32, f32, s32, s32, s32);

/* How far a count has come, from 0 to 1. */
static __inline__ f32 part_of(s32 count, f32 whole) {
    return count / whole;
}

/* The square of a number. */
static __inline__ f32 squared(f32 x) {
    return x * x;
}

/* v with x added to its first three lanes. */
static __inline__ vu0_q add_x_xyz(vu0_q v, vu0_q x) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* The axis that points up. */
static __inline__ vu0_q up_axis(void) {
    vu0_q v[1];

    v[0] = vu0_rotated_axis();
    return v[0];
}

/* Puts a point a little above a moby. */
static __inline__ void above(vu0_q *out, const Moby *moby) {
    *out = vu0_add_xyz(moby->position, vu0_scale_xyz(up_axis(), vu0_const_x(0x3F000000)));
}

/* The place in front of a moby, along its third axis. */
static __inline__ vu0_q ahead(const Moby *moby, vu0_q distance) {
    const vu0_q *axes = moby->basis;

    return vu0_add_xyz(moby->position, vu0_scale_xyz(axes[2], distance));
}

/* The axes of a ring that stands across a moby's third axis. */
static __inline__ void ring_axes(vu0_q *m, const vu0_q *axes) {
    m[0] = axes[2];
    m[1] = axes[0];
    m[2] = axes[1];
}

/* Draws a sheet that faces the camera. */
static __inline__ void draw_sheet(const vu0_q *at, f32 width, f32 height) {
    vu0_q up = up_axis();
    {
        vu0_q m[4];
        vu0_q way, back, front, side, top;
        s32 i, acc;

        way = vu0_sub_xyz(D_L00_0022CAC0, *at);
        front = vu0_copy(way);
        side = vu0_cross_acc(front, up, front, acc);
        top = vu0_cross_acc(side, front, side, acc);
        side = vu0_resize_at_acc(&side, width, &acc);
        top = vu0_resize_at_acc(&top, height, &acc);
        back = vu0_resize_at_acc(&way, 0.0f, &acc);
        back = vu0_add_xyz(back, *at);
        m[0] = front;
        m[1] = side;
        m[2] = top;
        m[3] = vu0_set_w(back, vu0_w_const(0x3F80));
        for (i = 0; i < 4; i++) {
            transform(&D_L00_00222350[i], &unit_square_corners_pal[i], m);
        }
    }
}

/* Draws the flat ring of the first frames, which grows and then fades. */
static __inline__ void draw_ring(Moby *moby, Vars *vars) {
    vu0_q *basis = moby->basis;
    vu0_q m[4];
    f32 size = lerp_float_pal(2.0f, 15.0f, squared(part_of(vars->time, 17.0f))) * vars->size;
    s32 color = 0x80B08060;

    m[0] = vu0_scale_xyz(basis[0], vu0_float_x(size));
    m[1] = vu0_scale_xyz(basis[1], vu0_float_x(size));
    m[2] = vu0_scale_xyz(basis[2], vu0_float_x(size));
    m[3] = vu0_add_xyz(moby->position, vu0_scale_xyz(m[2], vu0_const_x(0x3E99999A)));
    if (vars->time > 9) {
        color = (lerp_int(128, 0, (vars->time - 9) / 8.0f) << 24) | 0xB08060;
    }
    draw_sphere(&D_00221388, m, 32, part_of(game_frame_count % 25, 25.0f), color, 7, 0, 0.6f, -3.0f);
}

/* Draws the rings that rise one after the other. */
static __inline__ void draw_rings(Moby *moby, Vars *vars) {
    s32 total, step, rise, life;
    f32 half;

    half = vars->size * 0.5f + 0.5f;
    total = half * 59.0f;
    step = half * 6.0f;
    rise = half * 8.0f;
    life = half * 29.0f;
    if (vars->time < total) {
        vu0_q m[4];
        f32 scale = vars->size * 0.75f + 0.25f;
        f32 shift = 0.0f;
        f32 spin = (game_frame_count % 12) / -12.0f;
        s32 i;

        m[3] = moby->position;
        for (i = 0; i < 6; i++) {
            s32 start = i * step;

            if (vars->time < start) {
                break;
            }
            if (vars->time < start + life) {
                s32 age = vars->time - start;
                f32 fade, size;
                Ring *rings;
                s32 kind;

                if (age > rise) {
                    fade = 1.0f - (f32)(age - rise) / (f32)(life - rise);
                } else {
                    fade = 1.0f;
                }
                fade *= 1.0f - i * 0.15f;
                if (i & 1) {
                    kind = 43;
                    rings = D_L01_003ABBF8;
                } else {
                    kind = 21;
                    rings = D_L01_003ABB70;
                }
                rings[0].color = color_mix_pal(vars->color | 0x08000000, 0x08808080, 0.6f);
                rings[1].color = color_mix_pal(vars->color, vars->color | 0x40000000, fade);
                rings[2].color = color_mix_pal(vars->color, 0xFFFFFF, 0.3f);
                ring_axes(m, moby->basis);
                size = lerp_float_pal(2.5f, 7.0f, (f32)age / (f32)life) * vars->size;
                m[1] = vu0_scale_xyz(m[1], vu0_float_x(size));
                m[2] = vu0_scale_xyz(m[2], vu0_float_x(size));
                if (age < rise) {
                    fade = 1.0f - (f32)age / (f32)rise;
                    fade *= fade;
                    size = lerp_float_pal(2.5f, 8.0f, 1.0f - fade);
                    m[3] = vu0_copy_z(m[3], moby->position);
                } else {
                    fade = (f32)(age - rise) / (f32)(life - rise);
                    fade *= fade;
                    size = lerp_float_pal(8.0f, 0.5f, fade);
                    m[3] = vu0_copy_z(m[3], add_x_xyz(moby->position, vu0_float_x(fade * 5.0f)));
                }
                m[0] = vu0_scale_xyz(m[0], vu0_float_x(size * scale));
                draw_glow_tube(&D_00221388, m, rings, 3, kind, shift + i * -0.03f, spin + i * -0.08f, 0, 8, 1);
            }
        }
    }
}

/* Draws a growing charge: a flat ring at its start, a row of rings that rise from it, and a glow while it is in sight. */
void missile_draw_charge_rings(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q point;

    if (moby->state < 8 || moby->state > 10) {
        missile_draw(moby);
    }
    point = ahead(moby, vu0_const_x(0x40800000));
    if (effect_sphere_is_visible(&D_00221388, &point, 128.0f, 10.0f) == -1) {
        return;
    }
    if (vars->time < 17) {
        draw_ring(moby, vars);
    }
    draw_rings(moby, vars);
    if (vars->seen[current_view] != 0) {
        s32 end;

        if (vars->seen[current_view] == 2) {
            vu0_q head;

            above(&head, moby);
            if (coll_test_line(&D_L00_0022CAC0, &head, 2, vars->owner, 0) != 0) {
                vars->seen[current_view] = 0;
            } else {
                vars->seen[current_view] = 1;
            }
        }
        end = lerp_int(8, 17, vars->size);
        if (vars->seen[current_view] != 0 && vars->time < end) {
            s32 peak = lerp_int(2, 4, vars->size);
            f32 fade, distance, alpha, width, height;
            s32 color;
            vu0_q at, way, gap;

            if (vars->time < peak) {
                fade = (f32)(vars->time + 1) / (f32)peak;
            } else {
                fade = 1.0f - (f32)(vars->time - peak) / (f32)(end - peak);
            }
            distance = 0.1f;
            alpha = lerp_float_pal(distance, 0.4f, vars->size) * fade;
            width = lerp_float_pal(0.0075f, 0.04f, vars->size);
            width -= width * -0.75f * (1.0f - fade);
            height = lerp_float_pal(0.006f, 0.03f, vars->size);
            height -= height * 0.9f * (1.0f - fade);
            gs_set_blend_mode(&D_L00_00222350, 6, 1, 1);
            gs_set_texture_pal(&D_L00_00222350, 11);
            copy_aligned(D_L00_00222358, entry(strip_texcoord_sets_pal, 3), 0x20);
            color = vars->color | ((s32)(alpha * 255.0f) << 24);
            D_L00_00222354[0] = color;
            D_L00_00222354[1] = color;
            D_L00_00222354[2] = color;
            D_L00_00222354[3] = color;
            way = vu0_sub_xyz(moby->position, D_L00_0022CAC0);
            gap = vu0_resize_copy(way, distance);
            at = vu0_add_xyz(D_L00_0022CAC0, gap);
            draw_sheet(&at, width, height);
            draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
        }
    }
}
