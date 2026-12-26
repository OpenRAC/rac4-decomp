/* cflags: @divpad -mvu0-use-vf0-vf7 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* The quaternion that turns by an angle about a unit axis. */
static __inline__ vu0_q axis_angle(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q pair = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, pair), vu0_clear_here(), pair);
}

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;

typedef struct {
    f32 angle[6];
    u8 pad18[4];
    s16 core_frames;
    s16 life_frames;
    f32 core_per_frame;
    f32 life_per_frame;
    s16 core_fade_frames;
    s16 glow_fade_frames;
    f32 core_fade_per_frame;
    f32 glow_fade_per_frame;
    s16 flash_frames;
    s16 ray_frames;
    f32 ray_per_frame;
    f32 flash_per_frame;
    s32 warp_frames;
    f32 warp_per_frame;
} Blast;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Blast *blast;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 quad_corners;
extern vu0_q cameras[];
extern vu0_q refraction_quad_corners[];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void gs_set_register_cached(void *, s32, s64, s32);
extern s32 timer_tick_short(s16 *);
extern f32 cubic_hermite_scalar(f32, f32, f32, f32, f32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern vu0_q view_project_point(vu0_q);
extern void world_point_to_screen(vu0_q, f32 *, f32 *);
extern void quad_set_texture_state(Quad *, s32, s32, s64);

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The sum of two vectors, by address. */
static __inline__ void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* The difference of two vectors, by address. */
static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* The length of a vector that comes twice. */
static __inline__ f32 length_of(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones()), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q sum[2];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;

    copy_to(&r, &v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion that turns by an angle about an axis of any length. */
static __inline__ void quaternion_about(vu0_q *out, vu0_q axis, f32 angle) {
    *out = axis_angle(unit(axis), angle);
}

/* A vector turned by a quaternion. */
static __inline__ vu0_q rotate(vu0_q v, vu0_q q) {
    return vu0_spin(v, vu0_scale(q, vu0_root2_x()));
}

/* A vector turned by a quaternion the other way. */
static __inline__ vu0_q rotate_back(vu0_q v, vu0_q q) {
    return vu0_spin_back(v, vu0_scale_root2(q));
}

/* A vector made five times as long. */
static __inline__ vu0_q five_times(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x40A00000));
}

/* A vector turned about an axis of any length. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q q, r;

    quaternion_about(&q, axis, angle);
    copy_to(&r, &v);
    *out = rotate_back(r, q);
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The cross product of two vectors, by address. */
static __inline__ void cross_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q left, right;

    copy_to(&left, a);
    copy_to(&right, b);
    *out = vu0_cross_xyz(right, left, right);
}

/* The side of a ray as a viewer sees it. */
static __inline__ vu0_q side_of(vu0_q ray, vu0_q view) {
    vu0_q out, r;

    cross_to(&r, &ray, &view);
    copy_to(&out, &r);
    return out;
}

/* A corner of the unit square put through a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r;
    vu0_q saved[1];

    r = vu0_turn4(*v, m);
    saved[0] = r;
    *out = r;
}

/* The axes of a view from a point to a target, and the point. */
static __inline__ void look_at(vu0_q *m, vu0_q from, vu0_q to, vu0_q up) {
    vu0_q forward, right, side;

    forward = unit(vu0_sub_xyz(to, from));
    right = unit(cross(up, forward));
    side = cross(forward, right);
    m[0] = forward;
    m[3] = from;
    m[1] = right;
    m[2] = side;
}

/* Turns the second and the third axis about the first. */
static __inline__ void spin(Vec *out, vu0_q *in, f32 angle) {
    vu0_q q = axis_angle(in[0], angle);

    out[1].q = rotate(in[1], q);
    out[2].q = rotate(in[2], q);
}

/* Takes the second and the third axis as they are. */
static __inline__ void copy_axes(Vec *out, vu0_q *in) {
    out[1].q = in[1];
    out[2].q = in[2];
}

/* The four corners of the unit square put through a matrix. */
static __inline__ void place(vu0_q *out, vu0_q *m) {
    s32 j;

    for (j = 0; j < 4; j++) {
        transform(&out[j], &refraction_quad_corners[j], m);
    }
}

/* The value between a and b. */
static __inline__ f32 lerp(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

/* The value between 0 and b. */
static __inline__ f32 from_zero(f32 b, f32 t) {
    f32 zero = 0.0f;

    t = b * t;
    /* FAKEMATCH: the disc adds the 0.0f to t. Its min.s and max.s are the compiler's own, which needs -ffast-math, and with that
     * flag cse drops t + 0.0f as soon as it knows the 0.0f. The empty asm hides it; t is an operand so that local-alloc gives it
     * its register before the zero. */
    __asm__("" : "=f"(t), "=f"(zero) : "0"(t), "1"(zero), "f"(t));
    return t + zero;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* On to the next ray. */
static __inline__ void next_ray(s32 *ray) {
    (*ray)++;
}

#define SET_COLOR(value) \
    quad.color[3] = value; \
    quad.color[2] = value; \
    quad.color[1] = value; \
    quad.color[0] = value

#define SET_UV() \
    quad.uv[0][0] = 0.0f; \
    quad.uv[0][1] = 0.0f; \
    quad.uv[1][0] = 0.0f; \
    quad.uv[1][1] = 1.0f; \
    quad.uv[2][0] = 1.0f; \
    quad.uv[2][1] = 0.0f; \
    quad.uv[3][0] = 1.0f; \
    quad.uv[3][1] = 1.0f

#define END_AXES() \
    m[0].f[3] = 0.0f; \
    m[1].f[3] = 0.0f; \
    m[2].f[3] = 0.0f; \
    m[3].f[3] = 1.0f

/* FAKEMATCH: the disc saves $s3, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies),
 * and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void big_blast_draw(Moby *moby) __attribute__((register_precision(s3, 128)));

/* Draws the large blast: spinning quads along its axis and facing the camera that fade when
   close, then four rays towards the screen edges, a flash and a ring that warps the picture. */
void big_blast_draw(Moby *moby) {
    Quad quad;
    Vec m[4];
    vu0_q from_camera, up, axis;
    Blast *pvars;
    f32 distance, near_fade, facing, size, wide, t, c;
    s32 color, alpha, i;

    {
        s32 left = 3;
        do {
            left--;
        } while (left != -1);
    }
    {
    vu0_q gap = vu0_copy(vu0_sub_xyz(moby->position, cameras[0]));
    from_camera = gap;
    pvars = moby->blast;
    distance = length_of(gap, from_camera);
    }
    if (distance != 0.0f) {
        from_camera = vu0_scale_xyz(from_camera, vu0_float_x(1.0f / distance));
    }
    near_fade = 1.0f;
    if (distance < 11.0f) {
        if (distance <= 7.0f) {
            near_fade = 0.0f;
        } else {
            near_fade = (distance - 7.0f) * 0.25f;
        }
    }
    facing = dot_of(from_camera, moby->axes[0]);
    t = pvars->core_frames * pvars->core_per_frame;
    size = lerp(20.0f, 2.0f, t);
    if (pvars->core_frames < pvars->core_fade_frames) {
        c = pvars->core_frames * pvars->core_fade_per_frame;
        color = (s32)(c * (60.0f * facing) * facing) << 24;
    } else {
        color = (s32)(facing * (facing * 60.0f)) << 24;
    }
    if (fabs_asm(pvars->angle[0]) > 1e-5f) {
        spin(m, moby->axes, -pvars->angle[0]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[3].q = moby->position;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    quad_set_texture_state(&quad, 0x38, 1, 0x80);
    SET_COLOR(color | 0x7F7F7F);
    SET_UV();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    if (fabs_asm(pvars->angle[0]) > 1e-5f) {
        spin(m, moby->axes, pvars->angle[0]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[3].q = moby->position;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    t = pvars->life_frames * pvars->life_per_frame;
    size = lerp(4.0f, 1.0f, t);
    if (pvars->life_frames < pvars->glow_fade_frames) {
        c = cubic_hermite_scalar(1.0f, 0.0f, 1.0f, 2.0f, pvars->life_frames * pvars->glow_fade_per_frame);
    } else {
        c = 1.0f;
    }
    color = (s32)(c * (near_fade * 255.0f));
    alpha = (s32)(color * 0.2f) << 24;
    color <<= 24;
    SET_COLOR(alpha | 0xFFFFFF);
    if (fabs_asm(pvars->angle[1]) > 1e-5f) {
        spin(m, moby->axes, -pvars->angle[1]);
    } else {
        copy_axes(m, moby->axes);
    }
    wide = size * 1.5f;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    alpha = (s32)(c * (near_fade * 255.0f) * 1.5f);
    if (alpha > 255) {
        alpha = 255;
    }
    quad_set_texture_state(&quad, 0x39, 1, 0x80);
    {
    vu0_q basis[4];
    basis[3] = moby->position;
    SET_COLOR((alpha << 24) | 0xFFFFFF);
    SET_UV();
    if (fabs_asm(pvars->angle[2]) > 1e-5f) {
        spin(m, moby->axes, -pvars->angle[2]);
    } else {
        copy_axes(m, moby->axes);
    }
    wide = size * 1.25f;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    if (fabs_asm(pvars->angle[3]) > 1e-5f) {
        spin(m, moby->axes, -pvars->angle[3]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[3].q = moby->position;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    SET_COLOR(color | 0xFFFFFF);
    {
        vu0_q from, seen, above;

        from = vu0_sub_xyz(cameras[0], moby->position);
        from = vu0_resize_at(&from, 0.25f);
        from = vu0_add_xyz(moby->position, from);
        up = gravity_get_direction(basis[3], 1);
        copy_to(&axis, &up);
        copy_to(&seen, &up);
        copy_to(&above, &seen);
        look_at(basis, from, cameras[0], above);
    }
    if (fabs_asm(pvars->angle[4]) > 1e-5f) {
        spin(m, moby->axes, -pvars->angle[4]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[0].q = vu0_scale_xyz(basis[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    if (fabs_asm(pvars->angle[5]) > 1e-5f) {
        spin(m, moby->axes, -pvars->angle[5]);
    } else {
        copy_axes(m, basis);
    }
    wide = size * 0.75f;
    m[0].q = vu0_scale_xyz(basis[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    alpha = (s32)(((color >> 24) & 0xFF) * 0.2f) << 24;
    quad_set_texture_state(&quad, 0x38, 1, 0x80);
    SET_COLOR(alpha | 0xFFFFFF);
    if (fabs_asm(pvars->angle[1]) > 1e-5f) {
        spin(m, moby->axes, -pvars->angle[1]);
    } else {
        copy_axes(m, basis);
    }
    wide = size * 1.5f;
    m[0].q = vu0_scale_xyz(basis[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    if (!timer_tick_short(&pvars->ray_frames)) {
        Vec screen;

        screen.q = view_project_point(moby->position);
        if (28492.0f <= screen.f[0] && screen.f[0] <= 37082.0f && 28492.0f <= screen.f[1] && screen.f[1] <= 37082.0f) {
            f32 reach[4];
            vu0_q ray, pull, moved;
            f32 one, width, scale, below, right, u;
            s32 k;

            width = 8590.0f;
            scale = 1.0f / 8590.0f;
            screen.f[0] -= 28492.0f;
            screen.f[1] -= 28492.0f;
            c = pvars->ray_frames * pvars->ray_per_frame;
            color = (s32)(c * 64.0f) << 24;
            turn_about(&ray, axis, from_camera, 0.7853982f);
            quad_set_texture_state(&quad, 0xB, 1, 0x80);
            quad.registers[0] = 5;
            one = 1.0f;
            quad.uv[0][0] = 0.0f;
            quad.uv[0][1] = 1.0f;
            quad.uv[1][0] = 1.0f;
            quad.uv[1][1] = 1.0f;
            quad.uv[2][0] = 0.0f;
            quad.uv[2][1] = 0.0f;
            quad.uv[3][0] = 1.0f;
            quad.uv[3][1] = 0.0f;
            quad.color[1] = 0x104050;
            quad.color[0] = 0x104050;
            quad.color[3] = color | 0x104050;
            quad.color[2] = color | 0x104050;
            u = smaller(screen.f[0], screen.f[1]);
            u = u * scale;
            if (u < 0.5f) {
                reach[3] = from_zero(1.0f, u * 2.0f);
            } else {
                reach[3] = lerp(one, 6.0f, (u - 0.5f) * 2.0f);
            }
            below = width - screen.f[1];
            u = smaller(screen.f[0], below);
            u = u * scale;
            if (u < 0.5f) {
                reach[2] = from_zero(1.0f, u * 2.0f);
            } else {
                reach[2] = lerp(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            right = width - screen.f[0];
            u = smaller(right, below);
            u = u * scale;
            if (u < 0.5f) {
                reach[1] = from_zero(1.0f, u * 2.0f);
            } else {
                reach[1] = lerp(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            u = smaller(right, screen.f[1]);
            u = u * scale;
            if (u < 0.5f) {
                reach[0] = from_zero(1.0f, u * 2.0f);
            } else {
                /* FAKEMATCH: the second set of one. A constant set once and live out of its block counts as
                 * a new life in sched1, which then puts it in front of the stores. */
                one = 1.0f;
                reach[0] = lerp(one, 6.0f, (u - 0.5f) * 2.0f);
            }
            moved = resized(from_camera, 2.0f);
            copy_to(&pull, &moved);
            k = 0;
            do {
                vu0_q side, near, far, step;

                ray = vu0_resize_copy(ray, reach[k]);
                side = side_of(ray, from_camera);
                side = vu0_resize_at(&side, 0.01f);
                near = vu0_add_xyz(cameras[0], pull);
                add_to(&far, &moby->position, &ray);
                sub_to(&step, &near, &far);
                add_to(&quad.corner[0], &near, &side);
                sub_to(&quad.corner[1], &near, &side);
                add_to(&far, &step, &far);
                side = five_times(side);
                add_to(&quad.corner[2], &far, &side);
                sub_to(&quad.corner[3], &far, &side);
                gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
                if (k < 3) {
                    turn_about(&ray, ray, from_camera, 1.5707964f);
                }
                next_ray(&k);
            } while (k < 4);
        }
    }
    if (pvars->flash_frames != 0) {
        vu0_q offset, center, right, over, a, b, way, pushed, moved;

        c = pvars->flash_frames * pvars->flash_per_frame;
        quad_set_texture_state(&quad, 0xB, 4, 0x80);
        SET_COLOR(((s32)(c * 255.0f) << 24) | 0x808080);
        SET_UV();
        offset = vu0_sub_xyz(moby->position, cameras[0]);
        way = offset;
        way = vu0_resize_at(&way, 0.1f);
        copy_to(&pushed, &way);
        right = cross(up, offset);
        center = vu0_add_xyz(cameras[0], pushed);
        moved = resized(right, 0.075f);
        copy_to(&right, &moved);
        over = cross(offset, right);
        over = vu0_resize_at(&over, 0.075f);
        a = vu0_add_xyz(center, over);
        b = vu0_sub_xyz(center, over);
        quad.corner[0] = vu0_add_xyz(a, right);
        quad.corner[1] = vu0_sub_xyz(a, right);
        quad.corner[2] = vu0_add_xyz(b, right);
        quad.corner[3] = vu0_sub_xyz(b, right);
        gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    }
    if (multiplayer_match_mode == 0 && coop_campaign_active == 0 && pvars->warp_frames != 0 && pvars->warp_frames < 16) {
        vu0_q offset, center, right, over, a, b, way, moved;

        c = pvars->warp_frames * pvars->warp_per_frame;
        size = lerp(0.5f, 0.0f, c);
        offset = vu0_sub_xyz(moby->position, cameras[0]);
        way = vu0_resize_at(&offset, 0.3f);
        copy_to(&offset, &way);
        add_to(&center, &cameras[0], &offset);
        quad_set_texture_state(&quad, 0x36, 1, 0x80);
        quad.registers[3] = 0x800000004AUL;
        SET_COLOR(((s32)(c * 255.0f) << 24) | 0x808080);
        SET_UV();
        right = cross(up, offset);
        moved = vu0_resize_at(&right, size);
        copy_to(&right, &moved);
        over = cross(offset, right);
        over = vu0_resize_at(&over, size);
        a = vu0_add_xyz(center, over);
        b = vu0_sub_xyz(center, over);
        quad.corner[0] = vu0_add_xyz(a, right);
        quad.corner[1] = vu0_sub_xyz(a, right);
        quad.corner[2] = vu0_add_xyz(b, right);
        quad.corner[3] = vu0_sub_xyz(b, right);
        gs_set_register_cached(&quad_corners, 0x47, 0x31001, 0);
        gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
        gs_set_register_cached(&quad_corners, 0x47, 0x33001, 0);
        {
            s32 j;
            for (j = 0; j < 4; j++) {
            }
        }
        for (i = 0; i < 4; i++) {
            world_point_to_screen(quad.corner[i], &quad.uv[i][0], &quad.uv[i][1]);
            quad.uv[i][0] = larger(smaller(quad.uv[i][0], 0.9f), 0.0f);
            quad.uv[i][1] = larger(smaller(quad.uv[i][1], 0.9f), 0.0f);
        }
        quad.registers[1] = texture_cache_get_tex0(-7, 1);
        quad.registers[2] = 0xFF9000000260UL;
        quad.registers[3] = 0x8000000054UL;
        quad.registers[0] = 0;
        gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    }
    }
}
