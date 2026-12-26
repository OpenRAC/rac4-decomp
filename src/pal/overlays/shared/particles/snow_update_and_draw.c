/* cflags: @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q r[4];
} Matrix;

typedef struct Particle {
    vu0_q f0;
    struct Particle *next;
    u16 previous_mask;
    u16 plane_mask;
    u16 f18;
    s8 cell_x;
    s8 cell_y;
    s8 cell_z;
    u8 pad1D[3];
} Particle;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Matrix f0;
    Matrix view_matrix;
    Matrix previous_clip_matrix;
    Matrix clip_matrix;
    vu0_q f100;
    vu0_q eye_position;
    Vec4 f120;
    Vec4 f130;
    vu0_q fall_velocity;
    Vec4 f150;
    vu0_q noise_seed;
    f32 previous_phase;
    f32 phase;
    s32 previous_frame;
    s32 last_frame;
    Particle particles[490];
    Particle *active_list;
    Particle *free_list;
    f32 box_size;
    f32 f3ECC;
    f32 inverse_box_size;
    f32 f3ED4;
    f32 f3ED8;
    f32 f3EDC;
    u16 f3EE0;
    u8 pad3EE2[0xE];
    vu0_q f3EF0;
    vu0_q f3F00;
    f32 f3F10;
    f32 f3F14;
    f32 f3F18;
    f32 fall_speed;
    f32 f3F20;
    f32 f3F24;
    u8 pad3F28[8];
} SnowState;

typedef struct {
    Matrix f0;
    u8 pad40[0x80];
    Matrix fC0;
    u8 pad100[0x40];
    vu0_q eye_position;
} ViewMatrices;

typedef struct {
    u8 pad0[0xA0];
    f32 fA0;
    u8 padA4[0xEC];
    vu0_q f190[2];
    u8 pad1B0[0x60];
    f32 projection_scale_x;
    f32 projection_scale_y;
} ViewProjectionState;

extern SnowState snow;
extern u8 snow_cell_bits[8][8];
extern ViewMatrices D_0022C980;
extern ViewProjectionState view_projection_state;
extern s32 screen_layer_drift_full[2];
extern s32 game_frame_count;
extern s32 D_00222FE0__pal;
extern void fill_words(void *, s32, s32);
extern void draw_program_set_mode(s32);
extern void snow_write_gs_state(void);

/* A vector of floats as one quadword. */
#define Q(v) (*(vu0_q *)&(v))

static inline void copy_matrix(Matrix *dst, const Matrix *src) {
    *dst = *src;
}

/* Steps the random number that f160 holds. */
static inline void next_random(void) {
    vu0_q v;
    __asm__("vrinit R, %0w" : : "j"(snow.noise_seed));
    __asm__("vrxor R, %0x" : : "j"(snow.noise_seed));
    v = snow.noise_seed;
    __asm__("vmr32.xyz %0, %0" : "+j"(v));
    snow.noise_seed = v;
    __asm__("vrnext.w %0, R" : "+j"(v));
    snow.noise_seed = v;
}

static inline void transpose(Matrix *m) {
    vu0_q a = m->r[0], b = m->r[1], c = m->r[2], d = m->r[3];
    vu0_q ab = vu0_low_pair(b, a);
    vu0_q cd = vu0_low_pair(d, c);
    vu0_q ab2 = vu0_high_pair(b, a);
    vu0_q cd2 = vu0_high_pair(d, c);

    m->r[0] = vu0_lower_pair(cd, ab);
    m->r[1] = vu0_upper_pair(cd, ab);
    m->r[2] = vu0_lower_pair(cd2, ab2);
    m->r[3] = vu0_upper_pair(cd2, ab2);
}

/* The plane or point q in the axes m; w stays. */
#define turn(q, m) vu0_turn_xyz_w(q, (m)->r, acc)

static inline u64 zero_pair(void) {
    return vu0_pair_const(0, 0);
}

/* Ones for the dot products and for the sums of absolute lanes: the disc keeps the two in slots of their own. */
static inline vu0_q ones_dot(void) {
    vu0_q v;
    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

static inline vu0_q ones_abs(void) {
    vu0_q v;
    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
    return v;
}

static inline u64 back_and(f32 far) {
    return vu0_pair_lit(-1.0f, far);
}

static inline vu0_q joined(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

#define SIDE_PLANES(p, tx, m) \
    r = 1.0f / sqrt_asm(tx * tx + 1.0f); \
    (p)[0] = turn(joined(vu0_pair_mixed(r, 0.0f), vu0_pair_mixed(r * tx, 0.0f)), m); \
    (p)[1] = turn(joined(vu0_pair_mixed(-r, 0.0f), vu0_pair_mixed(r * tx, 0.0f)), m);

#define OTHER_PLANES(p, ty, near, far, m) \
    r = 1.0f / sqrt_asm(ty * ty + 1.0f); \
    (p)[2] = turn(joined(vu0_pair_mixed(0.0f, r), vu0_pair_mixed(r * ty, 0.0f)), m); \
    (p)[3] = turn(joined(vu0_pair_mixed(0.0f, -r), vu0_pair_mixed(r * ty, 0.0f)), m); \
    (p)[4] = turn(vu0_pack(zero_pair(), vu0_pair_floats(1.0f, -near)), m); \
    (p)[5] = turn(vu0_pack(zero_pair(), back_and(far)), m);

#define turn4(v, m) vu0_turn4_row(v, (m)->r[0], (m)->r[1], (m)->r[2], (m)->r[3], acc)

static inline vu0_q abs_xyz(vu0_q v) {
    __asm__("vabs.xyz %0, %0" : "+j"(v));
    return v;
}

/*
 * x + y + z of v as a float; the vector of the sum is saved. begin is the first step. The four sums of the last two planes share
 * one slot: sum_to is the plain step, sum_last ends the life of ACC (so two equal sums stay in source order), sum_kept gives ACC on
 * in kept and sum_from takes it from there.
 */
#define sum(v, ones, begin)                                                                             \
    __extension__({                                                                                     \
        vu0_q w_ = v;                                                                                   \
        vu0_q o_ = ones();                                                                              \
        vu0_q r_, saved_[1];                                                                            \
        acc = begin(w_);                                                                                \
        vu0_sum_end(r_, w_, o_, acc);                                                                   \
        saved_[0] = r_;                                                                                 \
        vu0_read_x(r_);                                                                                 \
    })

#define sum_abs(v) sum(abs_xyz(v), ones_abs, vu0_sum4_start)

#define sum_to(r_, v, ones, begin)                                                                      \
    __extension__({                                                                                     \
        vu0_q w_ = v;                                                                                   \
        vu0_q o_ = ones();                                                                              \
        acc = begin(w_);                                                                                \
        vu0_sum_end(r_, w_, o_, acc);                                                                   \
        saved[0] = r_;                                                                                  \
        vu0_read_x(r_);                                                                                 \
    })

#define sum_last(r_, v, ones, begin)                                                                    \
    __extension__({                                                                                     \
        vu0_q w_ = v;                                                                                   \
        vu0_q o_ = ones();                                                                              \
        acc = begin(w_);                                                                                \
        vu0_sum_end_spent(r_, w_, o_, acc);                                                             \
        saved[0] = r_;                                                                                  \
        vu0_read_x(r_);                                                                                 \
    })

#define sum_kept(r_, v, ones, begin)                                                                    \
    __extension__({                                                                                     \
        vu0_q w_ = v;                                                                                   \
        vu0_q o_ = ones();                                                                              \
        acc = begin(w_);                                                                                \
        vu0_sum_end_to(r_, w_, o_, acc, kept);                                                          \
        saved[0] = r_;                                                                                  \
        vu0_read_x(r_);                                                                                 \
    })

#define sum_from(r_, v, ones)                                                                           \
    __extension__({                                                                                     \
        vu0_q w_ = v;                                                                                   \
        vu0_q o_ = ones();                                                                              \
        vu0_sum_end(r_, w_, o_, kept);                                                                  \
        saved[0] = r_;                                                                                  \
        vu0_read_x(r_);                                                                                 \
    })

static inline f32 dot4(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_mul(a, b);
    __asm__("vadday.x ACC, %0, %0y\n\tvmaddaz.x ACC, %1, %0z\n\tvmaddw.x %0, %1, %0w" : "+j"(v) : "j"(vu0_ones()));
    saved[0] = v;
    return vu0_read_x(v);
}

static inline f32 dot4_at(const vu0_q *a, const vu0_q *b) {
    return dot4(*a, *b);
}

static inline vu0_q add_w(vu0_q v, f32 d) {
    vu0_q x = vu0_float_x(d);
    __asm__("vaddx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static inline vu0_q sub_w(vu0_q v, f32 d) {
    vu0_q x = vu0_float_x(d);
    __asm__("vsubx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static inline s32 not_less(f32 a, f32 b) {
    s32 r = a >= b;
    return (u8)r;
}

/* Brings one axis of f120 back into 0 to f3ECC; end is a statement at the end of the second arm. */
#define WRAP(axis, get, end) \
    if (get(D_00270FC0.f120) < 0.0f) {                                              \
        vu0_q v = Q(D_00270FC0.f120);                                                   \
        vu0_q x = vu0_load_x(D_00270FC0.f3ECC);                                         \
        __asm__("vaddx." axis " %0, %0, %1x" : "+j"(v) : "j"(x));                       \
        Q(D_00270FC0.f120) = v;                                                         \
    } else if (not_less(get(D_00270FC0.f120), D_00270FC0.f3ECC)) {                  \
        vu0_q v = Q(D_00270FC0.f120);                                                   \
        vu0_q x = vu0_float_x(D_00270FC0.f3ECC);                                        \
        __asm__("vsubx." axis " %0, %0, %1x" : "+j"(v) : "j"(x));                       \
        Q(D_00270FC0.f120) = v;                                                         \
        end;                                                                            \
    }
#define GETX(v) vec_x(Q(v))
#define GETY(v) vec_y(Q(v))
#define GETZ(v) vec_z(Q(v))

static inline vu0_q set_x(vu0_q v, f32 a) {
    vu0_q x = vu0_float_x(a);
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static inline vu0_q set_y(vu0_q v, f32 a) {
    vu0_q x = vu0_float_x(a);
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* The start of the cell, counted from origin, that holds origin + d. */
static inline f32 snap(f32 d, f32 origin) {
    f32 size = snow.f3ECC;
    s32 n = (s32)(d * snow.f3ED4);

    return d < 0.0f ? origin + size * (f32)(n - 1) : origin + size * (f32)n;
}

static inline f32 at_x(const vu0_q *v) {
    return vec_x(*v);
}

static inline f32 at_y(const vu0_q *v) {
    return vec_y(*v);
}

static inline f32 at_z(const vu0_q *v) {
    return vec_z(*v);
}

static inline vu0_q one_zero_q(void) {
    return vu0_pair_const_q(0x3F800000, 0);
}

static inline vu0_q zero_one_q(void) {
    return vu0_pair_const_q(0, 0x3F800000);
}

static inline vu0_q zero_pair_q(void) {
    return vu0_pair_const_q(0, 0);
}

static inline void translation(Matrix *m, vu0_q pos) {
    m->r[0] = pcpyld_asm(zero_pair_q(), one_zero_q());
    m->r[1] = pcpyld_asm(zero_pair_q(), zero_one_q());
    m->r[2] = pcpyld_asm(one_zero_q(), zero_pair_q());
    m->r[3] = vu0_pack(vu0_pair_floats(-vec_x(pos), -vec_y(pos)), vu0_pair_lit(-vec_z(pos), 1.0f));
}

#define VIEW_MATRIX(m, pos, view)          \
    translation(m, pos);                   \
    (m)->r[0] = turn4((m)->r[0], view);    \
    (m)->r[1] = turn4((m)->r[1], view);    \
    (m)->r[2] = turn4((m)->r[2], view);    \
    (m)->r[3] = turn4((m)->r[3], view);

static inline void spline_matrix(Matrix *m, f32 a) {
    m->r[0] = joined(vu0_quad_floats(-a, 2.0f - a), vu0_quad_floats(a - 2.0f, a));
    m->r[1] = joined(vu0_quad_floats(a + a, a - 3.0f), vu0_quad_floats(3.0f - (a + a), -a));
    m->r[2] = joined(vu0_pair_mixed(-a, 0.0f), vu0_pair_mixed(a, 0.0f));
    m->r[3] = pcpyld_asm(zero_pair_q(), zero_one_q());
}

/* Which of the fourteen planes v lies behind, one bit for each. */
#define NEAR_MASK(mask, v)                         \
    {                                              \
        s32 bit;                                   \
                                                   \
        mask = 0;                                  \
        for (bit = 0; bit < 14; bit++) {           \
            if (dot4_at(&v, &planes[bit]) < 0.0f) {\
                mask |= 1 << bit;                  \
            }                                      \
        }                                          \
    }

static inline void put_float(s32 *at, f32 value) {
    *(f32 *)*at = value;
    *at += 4;
}

static inline void put_word(s32 *at, s32 value) {
    *(s32 *)*at = value;
    *at += 4;
}

static inline void put_quad(s32 *at, vu0_q value) {
    *(vu0_q *)*at = value;
    *at += 16;
}

static inline s32 start_packet(s32 *tag) {
    tag[0] = 0;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0x6C000000;
    return (s32)tag + 16;
}

/* Adds a particle to the packet and starts the next block of data when one is full. */
#define EMIT(X, Y, Z)                              \
    put_float(&vp, X); \
    put_float(&vp, Y); \
    put_float(&vp, Z); \
    put_word(&vp, p->f18); \
    put_quad(&vp, p->f0); \
    if (n >= 250) {                                \
        tag[3] = addr | (n << 16) | 0x6C000000;    \
        addr += n;                                 \
        n = 0;                                     \
        tag = (s32 *)vp; vp = start_packet(tag);\
    }

/*
 * Moves the falling particles around the camera, finds the ones in view and builds their drawing packet.
 * corner is read before it is set, as on the disc: its first instruction there is a vmove.w, which keeps x, y and z of the register.
 */
void snow_update_and_draw(void) {
    vu0_q planes[14];
    Matrix camera_axes;
    s32 acc, kept;
    f32 r, x, y, z, w, gx, gy, bx, by, bz;
    s32 i, j, k, turns, mask;
    s32 ip;
    s32 ic, jc, kc;
    vu0_q scale;

    scale = vu0_const_x(0x44800000);
    snow.fall_velocity = vu0_scale_xyz(*(vu0_q *)screen_layer_drift_full, scale);
    snow.fall_velocity = vu0_sub_z(snow.fall_velocity, vu0_load_x(snow.fall_speed));
    snow.fall_velocity = vu0_set_w(snow.fall_velocity, vu0_w_bits(0));
    snow.previous_frame = snow.last_frame;
    snow.last_frame = game_frame_count;
    snow.previous_phase = snow.phase;
    snow.phase += (f32)(snow.last_frame - snow.previous_frame) / (snow.f3F24 * 60.0f);
    if (snow.previous_phase >= 1.0f) {
        snow.previous_phase -= 1.0f;
        snow.phase -= 1.0f;
        next_random();
    }

    copy_matrix(&snow.f0, &snow.view_matrix);
    copy_matrix(&snow.view_matrix, &D_0022C980.f0);
    copy_matrix(&snow.previous_clip_matrix, &snow.clip_matrix);
    copy_matrix(&snow.clip_matrix, &D_0022C980.fC0);
    snow.f100 = vu0_add_xyz(snow.eye_position, vu0_scale_xyz(snow.fall_velocity, vu0_float_x((f32)(snow.last_frame - snow.previous_frame) * 0.016666668f)));
    snow.eye_position = vu0_scale_xyz(D_0022C980.eye_position, scale);

    x = vec_x(Q(snow.f150));
    y = vec_y(Q(snow.f150));
    z = vec_z(Q(snow.f150));
    w = vec_w(Q(snow.f150));
    gx = x * 2048.0f / view_projection_state.projection_scale_x;
    gy = y * 2048.0f / view_projection_state.projection_scale_y;
    for (turns = 13; turns != -1; turns--) {
    }
    copy_matrix(&camera_axes, &snow.view_matrix);
    transpose(&camera_axes);
    SIDE_PLANES(&planes[0], x, &camera_axes);
    OTHER_PLANES(&planes[0], y, z, w, &camera_axes);
    SIDE_PLANES(&planes[6], gx, &camera_axes);
    OTHER_PLANES(&planes[6], gy, z, w, &camera_axes);
    for (ip = 0; ip < 6; ip++) {
        f32 d = snow.box_size * 0.5f * sum_abs(planes[ip]);
        planes[ip] = add_w(planes[ip], d);
    }
    for (ip = 0; ip < 6; ip++) {
        f32 d = snow.box_size * 0.5f * sum_abs(planes[6 + ip]);
        planes[6 + ip] = sub_w(planes[6 + ip], d);
    }
    planes[12] = Q(snow.f3EF0);
    planes[13] = Q(snow.f3EF0);
    {
    /* FAKEMATCH: pinned. The sum of the first plane (s1) lives two insns less than this one, so local-alloc gives $vf6 to s1 first; on
     * the disc s1 is in $vf7. */
    register vu0_q d1 __asm__("vf6");
    vu0_q s1, s2, d2, saved[1];

    planes[12] = add_w(planes[12], snow.box_size * 0.5f * sum_to(s1, abs_xyz(Q(snow.f3EF0)), ones_abs, vu0_sum4_start));
    planes[13] = sub_w(planes[13], snow.box_size * 0.5f * sum_last(s2, abs_xyz(Q(snow.f3EF0)), ones_abs, vu0_sum4_start));
    planes[12] = add_w(planes[12], sum_kept(d1, vu0_mul(snow.f100, Q(snow.f3EF0)), ones_dot, vu0_sum_start));
    planes[13] = add_w(planes[13], sum_from(d2, vu0_mul(snow.f100, Q(snow.f3EF0)), ones_dot));
    Q(snow.f120) = vu0_add_xyz(Q(snow.f120), vu0_scale_xyz(snow.fall_velocity, vu0_float_x((f32)(snow.last_frame - snow.previous_frame) * 0.016666668f)));
    }
    /* FAKEMATCH: no instruction. The disc issues the sum of the first dot product in front of the load of f140, which has the higher
     * priority: sched1 lifts an insn that sets a value once which outlives the block, so ACC (kept) is read behind it. The asm stands in
     * this arm because behind the join it would keep the slot of the branch there empty. */
    WRAP("x", GETX, __asm__("" : : "l"(kept)))
    WRAP("y", GETY, )
    WRAP("z", GETZ, )

    {
    vu0_q corner;
    vu0_q center;
    vu0_q lo, hi, min, max, dir;

    min = vu0_pack(vu0_pair_const(0x4E6E6B28, 0x4E6E6B28), vu0_pair_const(0x4E6E6B28, 0x3F800000));
    max = vu0_pack(vu0_pair_const(0xCE6E6B28, 0xCE6E6B28), vu0_pair_const(0xCE6E6B28, 0x3F800000));
    corner = vu0_set_w(corner, vu0_w_bits(0x3F800000));
    for (ic = 0; ic < 2; ic++) {
        corner = vu0_set_z(corner, vu0_float_x(ic ? z : w));
        for (jc = 0; jc < 2; jc++) {
            f32 cz = vu0_lane_z(corner);
            corner = set_y(corner, jc == 0 ? -y * cz : y * cz);
            for (kc = 0; kc < 2; kc++) {
                vu0_q v;
                f32 cz = vu0_lane_z(corner);
                corner = set_x(corner, kc == 0 ? -x * cz : x * cz);
                v = turn(corner, &camera_axes);
                min = vu0_min_xyz(min, v);
                max = vu0_max_xyz(max, v);
            }
        }
    }

    {
    s32 size[3];
    Matrix previous;
    Matrix current;
    Matrix m;

    lo = Q(snow.eye_position);
    hi = vu0_add_xyz(lo, max);
    lo = vu0_add_xyz(lo, min);
    center = lo;
    center = vu0_add_xyz(center, hi);
    center = vu0_scale_xyz(center, vu0_const_x(0x3F000000));
    center = vu0_sub_xyz(center, vu0_scale_xyz(vu0_pack(vu0_pair_const(0x3FC00000, 0x3FC00000), vu0_pair_const(0x3FC00000, 0)), vu0_float_x(snow.f3ECC)));
    bx = vec_x(lo) - vu0_lane_x(Q(snow.f120));
    bx = snap(bx, vu0_lane_x(Q(snow.f120)));
    by = vec_y(lo) - vu0_lane_y(Q(snow.f120));
    by = snap(by, vu0_lane_y(Q(snow.f120)));
    bz = vec_z(lo) - vu0_lane_z(Q(snow.f120));
    bz = snap(bz, vu0_lane_z(Q(snow.f120)));
    Q(snow.f130) = vu0_pack(vu0_pair_floats(bx, by), vu0_pair_lit(bz, 1.0f));
    dir = Q(snow.f130);
    {
    s32 cell0, cell1, cell2;
    s32 *packet_start, *tag, *count_slot;
    s32 vp;
    s32 n, addr;
    u32 count;
    Particle *p, **link;

    cell0 = (s32)((vec_x(lo) - vec_x(dir)) * snow.inverse_box_size);
    cell1 = (s32)((vec_y(lo) - vec_y(dir)) * snow.inverse_box_size);
    cell2 = (s32)((vec_z(lo) - vec_z(dir)) * snow.inverse_box_size);
    size[0] = (s32)((vec_x(hi) - vec_x(dir)) * snow.inverse_box_size) - cell0 + 1;
    size[1] = (s32)((vec_y(hi) - vec_y(dir)) * snow.inverse_box_size) - cell1 + 1;
    size[2] = (s32)((vec_z(hi) - vec_z(dir)) * snow.inverse_box_size) - cell2 + 1;
    fill_words(snow_cell_bits, 0, size[0] * 8);
    draw_program_set_mode(0xB);
    snow_write_gs_state();

    packet_start = (s32 *)D_00222FE0__pal;
    *(s32 *)D_00222FE0__pal = 0x10000000;
    *(s32 *)(D_00222FE0__pal + 4) = 0;
    *(s32 *)(D_00222FE0__pal + 8) = 0x1000404;
    *(s32 *)(D_00222FE0__pal + 12) = 0x6C000000;
    tag = packet_start;
    D_00222FE0__pal += 16;
    vp = D_00222FE0__pal;
    VIEW_MATRIX(&previous, snow.f100, &snow.previous_clip_matrix)
    *(Matrix *)vp = previous;
    vp += 0x40;
    VIEW_MATRIX(&current, snow.eye_position, &snow.clip_matrix)
    *(Matrix *)vp = current;
    vp += 0x40;
    *(u64 *)vp = 0x90AE400000008001ULL; vp += 8;
    *(s32 *)vp = 0x34343431; vp += 4;
    *(s32 *)vp = 4; vp += 4;
    *(f32 *)vp = snow.f3F20; vp += 4;
    count_slot = (s32 *)vp; vp += 4;
    *(f32 *)vp = snow.f3F10; vp += 4;
    *(f32 *)vp = snow.f3F14; vp += 4;
    *(vu0_q *)vp = Q(view_projection_state.f190[0]);
    *(f32 *)(vp + 12) = snow.box_size;
    vp += 16;
    *(vu0_q *)vp = Q(view_projection_state.f190[1]);
    *(f32 *)(vp + 12) = (vu0_lane_w(Q(snow.f150)) + snow.box_size * 0.6f) / view_projection_state.fA0;
    vp += 16;
    *(vu0_q *)vp = snow.f3F00;
    vp += 16;
    *(vu0_q *)vp = snow.f3EF0;
    vp += 16;
    {
        vu0_q r[1];
        vu0_q u;
        f32 t;

        spline_matrix(&m, snow.f3ED8);
        t = snow.previous_phase;
        u = joined(vu0_quad_floats(t * t * t, t * t), vu0_pair_mixed(t, 1.0f));
        u = turn4(u, &m);
        r[0] = u;
        *(vu0_q *)vp = vu0_scale(u, vu0_float_x(snow.f3F20 / snow.box_size));
        vp += 16;
        t = snow.phase;
        u = joined(vu0_quad_floats(t * t * t, t * t), vu0_pair_mixed(t, 1.0f));
        u = turn4(u, &m);
        r[0] = u;
        *(vu0_q *)vp = vu0_scale(u, vu0_float_x(snow.f3F20 / snow.box_size));
        vp += 16;

    }
    *(vu0_q *)vp = snow.noise_seed;
    vp += 16;

    count = 0;
    addr = 0;
    n = ((vp - (s32)packet_start) >> 4) - 1;
    link = &snow.active_list;
    while ((p = *link) != NULL) {
        s32 ix, iy, iz, nx, ny, nz;
        s32 cx, cy, cz;
        f32 px, py, pz;
        vu0_q v;

        cx = p->cell_x;
        cy = p->cell_y;
        cz = p->cell_z;
        p->previous_mask = p->plane_mask;
        px = at_x(&Q(snow.f130)) + snow.box_size * ((f32)cx + 0.5f);
        py = at_y(&Q(snow.f130)) + snow.box_size * ((f32)cy + 0.5f);
        pz = at_z(&Q(snow.f130)) + snow.box_size * ((f32)cz + 0.5f);
        nx = (s32)((px - at_x(&center)) * snow.f3ED4) - 1;
        ny = (s32)((py - at_y(&center)) * snow.f3ED4) - 1;
        nz = (s32)((pz - at_z(&center)) * snow.f3ED4) - 1;
        ix = cx - cell0 - nx * 8;
        iy = cy - cell1 - ny * 8;
        iz = cz - cell2 - nz * 8;
        px -= snow.f3ECC * (f32)nx;
        py -= snow.f3ECC * (f32)ny;
        pz -= snow.f3ECC * (f32)nz;
        v = vu0_sub_xyz(vu0_pack(vu0_pair_floats(px, py), vu0_pair_lit(pz, 1.0f)), snow.eye_position);
        NEAR_MASK(mask, v)
        p->plane_mask = mask;
        if (ix >= 0 && ix < 8 && iy >= 0 && iy < 8 && iz >= 0 && iz < 8) {
            snow_cell_bits[ix][iy] |= 1 << iz;
        }
        if (snow.f3EE0 & (p->previous_mask & p->plane_mask)) {
            *link = p->next;
            p->next = snow.free_list;
            snow.free_list = p;
        } else {
            n += 2;
            count++;
            EMIT(px, py, pz)
            if (count >= 490) {
                goto done;
            }
            link = &p->next;
        }
    }
    if (count < 490) {
        f32 ox = vu0_lane_x(Q(snow.f130)) + snow.box_size * ((f32)cell0 + 0.5f);

        for (i = 0; i < size[0]; i++) {
            f32 oy;

            bx = ox + snow.box_size * (f32)i;
            oy = vu0_lane_y(Q(snow.f130)) + snow.box_size * ((f32)cell1 + 0.5f);

            for (j = 0; j < size[1]; j++) {
                if (snow_cell_bits[i][j] + 1 != 1 << size[2]) {
                    f32 oz;

                    by = oy + snow.box_size * (f32)j;
                    oz = vu0_lane_z(Q(snow.f130)) + snow.box_size * ((f32)cell2 + 0.5f);

                    for (k = 0; k < size[2]; k++) {
                        if (!((snow_cell_bits[i][j] >> k) & 1)) {
                            vu0_q v;
                            bz = oz + snow.box_size * (f32)k;
                            v = vu0_sub_xyz(vu0_pack(vu0_pair_floats(bx, by), vu0_pair_lit(bz, 1.0f)), snow.eye_position);

                            NEAR_MASK(mask, v)
                            if (!(mask & snow.f3EE0)) {
                                p = snow.free_list;
                                snow.free_list = p->next;
                                p->previous_mask = 0xFFFF;
                                p->plane_mask = mask;
                                p->cell_x = cell0 + i;
                                p->cell_y = cell1 + j;
                                p->cell_z = cell2 + k;
                                p->f18 = (s32)snow.f3F18;
                                /* FAKEMATCH: a second store of the same value, which reload_cse_regs takes out. i (14 uses in 149 insns) and
                                 * the address of the row (11 in 117) all but tie for $t7; one insn more in this loop gives it to i. */
                                p->plane_mask = mask;
                                p->next = snow.active_list;
                                snow.active_list = p;
                                n += 2;
                                count++;
                                EMIT(bx, by, bz)
                                if (count >= 490) {
                                    goto done;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
done:
    *count_slot = count;
    if (n > 0) {
        tag[3] = addr | (n << 16) | 0x6C000000;
        D_00222FE0__pal = vp;
    } else {
        D_00222FE0__pal = (s32)tag;
    }
    *(s32 *)D_00222FE0__pal = 0x14000000;
    *(s32 *)(D_00222FE0__pal + 4) = 0x11000000;
    *(s32 *)(D_00222FE0__pal + 8) = 0x10000000;
    *(s32 *)(D_00222FE0__pal + 12) = 0;
    {
        s32 total = (D_00222FE0__pal - (s32)packet_start) >> 4;

        D_00222FE0__pal += 16;
        packet_start[0] = total + 0x10000000;
    }
    if (count == 0) {
        D_00222FE0__pal = (s32)packet_start;
    }
    }
    }
    }
}
