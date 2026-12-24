/* Not matching yet: SIZE ours 7532 / disc 7596 (tools/try_func.py func_L01_004027A0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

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

extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_00222B10;
extern vu0_q D_00230280[];
extern vu0_q D_003B7B70[];
extern u64 func_00448F98(s32, s32);
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern void func_0044DE80(void *, s32, s64, s32);
extern s32 func_00453508(s16 *);
extern f32 func_00473B10(f32, f32, f32, f32, f32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern vu0_q func_L00_005AB750(vu0_q);
extern void func_L01_00549EE0(vu0_q, f32 *, f32 *);
extern void func_L01_0055B1C0(Quad *, s32, s32, s64);

/* The square root of 2 in the x lane; the word stays a quadword. */
static __inline__ vu0_q root2_quad(void) {
    vu0_q x, quad;
    s32 word;

    __asm__("lui %0, 0x3FB5" : "=r"(word));
    __asm__("ori %0, %0, 0x4F3" : "+r"(word));
    __asm__("qmtc2 %0, %1" : "=r"(quad), "=j"(x) : "0"(word));
    return x;
}

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q product, sum, root;
    vu0_q saved[2];

    product = vu0_mul(v, v);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(product), "m"(saved[1]));
    __asm__("vsqrt Q, %1x" : "=m"(saved[1]) : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq\n\tvaddq.x %0, $vf0, Q" : "=j"(root) : "0"(sum), "m"(saved[1]));
    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q product, sum;
    vu0_q saved[2];

    product = vu0_mul(a, b);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(product), "m"(saved[1]));
    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void normalize(vu0_q *v) {
    vu0_q product, sum, r;
    vu0_q saved[2];
    s32 bits;

    product = vu0_square(*v);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vu0_ones()), "j"(product), "m"(saved[1]));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    __asm__("vrsqrt Q, $vf0w, %1x" : "=m"(saved[1]) : "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq" : : "m"(saved[1]));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(*v));
        *v = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *v = saved[1] = r;
    }
}

/* The quaternion that turns by an angle about a unit axis. */
static __inline__ vu0_q axis_angle(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q pair = vu0_from_quad(vu0_call_c60(angle * 0.5f, vf15));

    return vu0_sub_y_w(vu0_scale_xyz(axis, pair), vu0_clear(), pair);
}

/* v turned by a quaternion. */
static __inline__ vu0_q rotate(vu0_q v, vu0_q q) {
    return vu0_spin(v, vu0_scale(q, vu0_root2_x()));
}

/* v turned by a quaternion the other way. */
static __inline__ vu0_q rotate_back(vu0_q v, vu0_q q) {
    vu0_q t;

    q = vu0_scale(q, root2_quad());
    __asm__("vopmula.xyz ACC, %1, %2\n\tvmsubaw.xyz ACC, %2, %1w\n\tvopmsub.xyz %0, %2, %1" : "=&j"(t) : "j"(q), "j"(v) : "memory");
    __asm__("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %0, $vf0w\n\tvopmsub.xyz %0, %2, %1" : "+j"(v) : "j"(q), "j"(t) : "memory");
    return v;
}

/* v scaled to length one; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    normalize(&v);
    return v;
}

static __inline__ void quaternion_about(vu0_q *out, vu0_q axis, f32 angle) {
    *out = axis_angle(unit(axis), angle);
}

/* v turned about an axis of any length. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q q;

    quaternion_about(&q, axis, angle);
    *out = rotate_back(v, q);
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    s32 acc;

    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %0, %1" : "+j"(b) : "j"(a), "l"(acc));
    return b;
}

/* v through a matrix of four columns. */
static __inline__ void transform(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r;
    vu0_q saved[1];

    r = vu0_turn4(*v, m);
    saved[0] = r;
    *out = r;
}

/* The axes of a view from a point to a target, and the point. */
static __inline__ void look_at(vu0_q *m, vu0_q from, vu0_q to, vu0_q up) {
    vu0_q forward;
    vu0_q right;

    forward = unit(vu0_sub_xyz(to, from));
    right = unit(cross(up, forward));
    m[0] = forward;
    m[3] = from;
    m[1] = right;
    m[2] = cross(forward, right);
}

/* Turn the second and third of in's axes about the first. */
static __inline__ void spin(Vec *out, vu0_q *in, f32 angle) {
    vu0_q q = axis_angle(in[0], angle);

    out[1].q = rotate(in[1], q);
    out[2].q = rotate(in[2], q);
}

static __inline__ void copy_axes(Vec *out, vu0_q *in) {
    out[1].q = in[1];
    out[2].q = in[2];
}

static __inline__ f32 fmin_asm(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static __inline__ f32 fmax_asm(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static __inline__ f32 lerp(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

static __inline__ void place(vu0_q *out, vu0_q *m) {
    s32 j;

    for (j = 0; j < 4; j++) {
        transform(&out[j], &D_003B7B70[j], m);
    }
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

/* Draws the big blast: spinning quads along its axis and facing the camera that fade when it is close, then four rays
 * towards the edges of the screen, a flash and a ring that bends the picture. */
void func_L01_004027A0(Moby *moby) {
    Quad quad;
    Vec m[4];
    vu0_q from_camera, up, axis;
    Blast *blast;
    f32 distance, near_fade, facing, size, wide, t, c;
    s32 color, alpha, i;

    {
        s32 left = 3;
        do {
            left--;
        } while (left != -1);
    }
    from_camera = vu0_copy(vu0_sub_xyz(moby->position, D_00230280[0]));
    blast = moby->blast;
    distance = length_of(from_camera);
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
    t = blast->core_frames * blast->core_per_frame;
    size = lerp(20.0f, 2.0f, t);
    if (blast->core_frames < blast->core_fade_frames) {
        c = blast->core_frames * blast->core_fade_per_frame;
        color = (s32)(c * 60.0f * facing * facing) << 24;
    } else {
        color = (s32)(facing * 60.0f * facing) << 24;
    }
    if (fabs_asm(blast->angle[0]) > 1e-5f) {
        spin(m, moby->axes, -blast->angle[0]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[3].q = moby->position;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    func_L01_0055B1C0(&quad, 0x38, 1, 0x80);
    SET_COLOR(color | 0x7F7F7F);
    SET_UV();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    if (fabs_asm(blast->angle[0]) > 1e-5f) {
        spin(m, moby->axes, blast->angle[0]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[3].q = moby->position;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    t = blast->life_frames * blast->life_per_frame;
    size = lerp(4.0f, 1.0f, t);
    if (blast->life_frames < blast->glow_fade_frames) {
        c = func_00473B10(1.0f, 0.0f, 1.0f, 2.0f, blast->life_frames * blast->glow_fade_per_frame);
    } else {
        c = 1.0f;
    }
    color = (s32)(c * 255.0f * near_fade);
    alpha = (s32)(color * 0.2f) << 24;
    color <<= 24;
    SET_COLOR(alpha | 0xFFFFFF);
    if (fabs_asm(blast->angle[1]) > 1e-5f) {
        spin(m, moby->axes, -blast->angle[1]);
    } else {
        copy_axes(m, moby->axes);
    }
    wide = size * 1.5f;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    alpha = (s32)(c * 255.0f * near_fade * 1.5f);
    if (alpha > 255) {
        alpha = 255;
    }
    func_L01_0055B1C0(&quad, 0x39, 1, 0x80);
    {
    vu0_q basis[4];
    basis[3] = moby->position;
    SET_COLOR((alpha << 24) | 0xFFFFFF);
    SET_UV();
    if (fabs_asm(blast->angle[2]) > 1e-5f) {
        spin(m, moby->axes, -blast->angle[2]);
    } else {
        copy_axes(m, moby->axes);
    }
    wide = size * 1.25f;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    if (fabs_asm(blast->angle[3]) > 1e-5f) {
        spin(m, moby->axes, -blast->angle[3]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[3].q = moby->position;
    m[0].q = vu0_scale_xyz(moby->axes[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    SET_COLOR(color | 0xFFFFFF);
    {
        vu0_q from = vu0_resize(vu0_sub_xyz(D_00230280[0], moby->position), 0.25f);

        from = vu0_add_xyz(moby->position, from);
        up = func_0047ACC0(basis[3], 1);
        axis = up;
        look_at(basis, from, D_00230280[0], up);
    }
    if (fabs_asm(blast->angle[4]) > 1e-5f) {
        spin(m, moby->axes, -blast->angle[4]);
    } else {
        copy_axes(m, moby->axes);
    }
    m[0].q = vu0_scale_xyz(basis[0], vu0_float_x(size));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(size));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(size));
    END_AXES();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    if (fabs_asm(blast->angle[5]) > 1e-5f) {
        spin(m, moby->axes, -blast->angle[5]);
    } else {
        copy_axes(m, basis);
    }
    wide = size * 0.75f;
    m[0].q = vu0_scale_xyz(basis[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    alpha = (s32)(((color >> 24) & 0xFF) * 0.2f) << 24;
    func_L01_0055B1C0(&quad, 0x38, 1, 0x80);
    SET_COLOR(alpha | 0xFFFFFF);
    if (fabs_asm(blast->angle[1]) > 1e-5f) {
        spin(m, moby->axes, -blast->angle[1]);
    } else {
        copy_axes(m, basis);
    }
    wide = size * 1.5f;
    m[0].q = vu0_scale_xyz(basis[0], vu0_float_x(wide));
    m[1].q = vu0_scale_xyz(m[1].q, vu0_float_x(wide));
    m[2].q = vu0_scale_xyz(m[2].q, vu0_float_x(wide));
    END_AXES();
    place(quad.corner, &m[0].q);
    func_0044DB58(&D_00222B10, &quad, 0, 0);
    if (!func_00453508(&blast->ray_frames)) {
        Vec screen;

        screen.q = func_L00_005AB750(moby->position);
        if (28492.0f <= screen.f[0] && screen.f[0] <= 37082.0f && 28492.0f <= screen.f[1] && screen.f[1] <= 37082.0f) {
            f32 reach[4];
            vu0_q ray, pull;

            f32 width, scale, below, right, u;

            width = 8590.0f;
            scale = 1.0f / 8590.0f;
            screen.f[0] -= 28492.0f;
            screen.f[1] -= 28492.0f;
            c = blast->ray_frames * blast->ray_per_frame;
            color = (s32)(c * 64.0f) << 24;
            turn_about(&ray, axis, from_camera, 0.7853982f);
            func_L01_0055B1C0(&quad, 0xB, 1, 0x80);
            quad.registers[0] = 5;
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
            u = fmin_asm(screen.f[0], screen.f[1]) * scale;
            if (u < 0.5f) {
                reach[3] = lerp(0.0f, 1.0f, u * 2.0f);
            } else {
                reach[3] = lerp(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            below = width - screen.f[1];
            u = fmin_asm(screen.f[0], below) * scale;
            if (u < 0.5f) {
                reach[2] = lerp(0.0f, 1.0f, u * 2.0f);
            } else {
                reach[2] = lerp(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            right = width - screen.f[0];
            u = fmin_asm(right, below) * scale;
            if (u < 0.5f) {
                reach[1] = lerp(0.0f, 1.0f, u * 2.0f);
            } else {
                reach[1] = lerp(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            u = fmin_asm(right, screen.f[1]) * scale;
            if (u < 0.5f) {
                reach[0] = lerp(0.0f, 1.0f, u * 2.0f);
            } else {
                reach[0] = lerp(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            pull = vu0_resize_copy(from_camera, 2.0f);
            i = 0;
            do {
                vu0_q side, near, far, step;

                ray = vu0_resize_copy(ray, reach[i]);
                side = cross(ray, from_camera);
                side = vu0_resize(side, 0.01f);
                near = vu0_add_xyz(D_00230280[0], pull);
                far = vu0_add_xyz(moby->position, ray);
                step = vu0_sub_xyz(near, far);
                quad.corner[0] = vu0_add_xyz(near, side);
                quad.corner[1] = vu0_sub_xyz(near, side);
                far = vu0_add_xyz(step, far);
                side = vu0_scale_xyz(side, vu0_const_x(0x40A00000));
                quad.corner[2] = vu0_add_xyz(far, side);
                quad.corner[3] = vu0_sub_xyz(far, side);
                func_0044DB58(&D_00222B10, &quad, 0, 0);
                if (i < 3) {
                    turn_about(&ray, ray, from_camera, 1.5707964f);
                }
                i++;
            } while (i < 4);
        }
    }
    if (blast->flash_frames != 0) {
        vu0_q offset, center, right, over, a, b;

        c = blast->flash_frames * blast->flash_per_frame;
        func_L01_0055B1C0(&quad, 0xB, 4, 0x80);
        SET_COLOR(((s32)(c * 255.0f) << 24) | 0x808080);
        SET_UV();
        offset = vu0_sub_xyz(moby->position, D_00230280[0]);
        center = vu0_add_xyz(D_00230280[0], vu0_resize(offset, 0.1f));
        right = cross(up, offset);
        right = vu0_resize(right, 0.075f);
        over = cross(offset, right);
        over = vu0_resize(over, 0.075f);
        a = vu0_add_xyz(center, over);
        b = vu0_sub_xyz(center, over);
        quad.corner[0] = vu0_add_xyz(a, right);
        quad.corner[1] = vu0_sub_xyz(a, right);
        quad.corner[2] = vu0_add_xyz(b, right);
        quad.corner[3] = vu0_sub_xyz(b, right);
        func_0044DB58(&D_00222B10, &quad, 0, 0);
    }
    if (D_0021E824 == 0 && D_0021E828 == 0 && blast->warp_frames != 0 && blast->warp_frames < 16) {
        vu0_q offset, center, right, over, a, b;

        c = blast->warp_frames * blast->warp_per_frame;
        size = lerp(0.5f, 0.0f, c);
        offset = vu0_sub_xyz(moby->position, D_00230280[0]);
        offset = vu0_resize(offset, 0.3f);
        center = vu0_add_xyz(D_00230280[0], offset);
        func_L01_0055B1C0(&quad, 0x36, 1, 0x80);
        quad.registers[3] = 0x800000004AUL;
        SET_COLOR(((s32)(c * 255.0f) << 24) | 0x808080);
        SET_UV();
        right = cross(up, offset);
        right = vu0_resize(right, size);
        over = cross(offset, right);
        over = vu0_resize(over, size);
        a = vu0_add_xyz(center, over);
        b = vu0_sub_xyz(center, over);
        quad.corner[0] = vu0_add_xyz(a, right);
        quad.corner[1] = vu0_sub_xyz(a, right);
        quad.corner[2] = vu0_add_xyz(b, right);
        quad.corner[3] = vu0_sub_xyz(b, right);
        func_0044DE80(&D_00222B10, 0x47, 0x31001, 0);
        func_0044DB58(&D_00222B10, &quad, 0, 0);
        func_0044DE80(&D_00222B10, 0x47, 0x33001, 0);
        {
            s32 j;
            for (j = 0; j < 4; j++) {
            }
        }
        for (i = 0; i < 4; i++) {
            func_L01_00549EE0(quad.corner[i], &quad.uv[i][0], &quad.uv[i][1]);
            quad.uv[i][0] = fmin_asm(quad.uv[i][0], 0.9f);
            quad.uv[i][0] = fmax_asm(quad.uv[i][0], 0.0f);
            quad.uv[i][1] = fmin_asm(quad.uv[i][1], 0.9f);
            quad.uv[i][1] = fmax_asm(quad.uv[i][1], 0.0f);
        }
        quad.registers[1] = func_00448F98(-7, 1);
        quad.registers[2] = 0xFF9000000260UL;
        quad.registers[3] = 0x8000000054UL;
        quad.registers[0] = 0;
        func_0044DB58(&D_00222B10, &quad, 0, 0);
    }
    }
}
