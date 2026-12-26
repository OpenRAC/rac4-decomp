/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    Vec points[15];
} SpreadCurve;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x100];
    SpreadCurve curves[10];
    Moby *targets[10];
    s32 target_count;
    u8 padA8C[0xA98 - 0xA8C];
    s32 point_count;
} SpreadShotPvars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    SpreadShotPvars *pvars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0;
};

typedef struct {
    u8 pad0[0x14];
    f32 aim_height;
} Size;

extern void vector_random_speed(vu0_q *, f32, f32);
extern void *moby_get_damage_vars(void *);
extern vu0_q bezier_point(vu0_q, vu0_q, vu0_q, vu0_q, f32);

/* Works out the length of a vector and gives back its Q. */
static __inline__ s32 measure(vu0_q v, vu0_q ones) {
    vu0_q saved[2];

    return vu0_sqrt_state(vu0_reduce_xyz(vu0_square(v), ones), saved);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v, vu0_q ones) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_square(v), ones), saved));
}

/* v scaled to a length, behind a root whose Q is q. A zero vector stays zero. */
static __inline__ vu0_q resize(const vu0_q *v, f32 length, const vu0_q *weight, s32 q) {
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, word;

    r = *v;
    word = vu0_word(length);
    scale = vu0_word_x(word);
    out = r;
    sum = vu0_sum_lo_xyz(vu0_square(out), *weight);
    vu0_rsqrt_on(scale, sum, q);
    saved[0] = sum;
    bits = vu0_low_word(sum);
    if (bits) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(out);
    }
    return out;
}

/* A copy of a vector, by address. */
static __inline__ void put(vu0_q *r, vu0_q v) {
    *r = v;
}

/* A copy of a vector, by value. */
static __inline__ vu0_q same(vu0_q v) {
    vu0_q r;

    put(&r, v);
    return r;
}

/* Writes w of a point. */
static __inline__ void set_w(Vec *v, f32 w) {
    v->q = vu0_set_w(v->q, vu0_upper((u64)vu0_bits(w) << 32));
}

/*
 * Lays ten curves from the moby to its targets, or to random points in front of it. second is read before it is set, as on the disc: the first
 * test turns round the z of the last curve's.
 */
void spread_shot_lay_curves(Moby *moby) {
    SpreadShotPvars *vars = moby->pvars;
    s32 i;
    s32 j;
    s32 acc;
    s32 q;

    for (i = 0; i < 10; i++) {
        vu0_q first;
        vu0_q second;
        vu0_q end;
        vu0_q front;
        vu0_q step;
        vu0_q dir;
        vu0_q p0;
        vu0_q p1;
        vu0_q p2;
        vu0_q p3;
        vu0_q point;
        vu0_q last;
        f32 one;
        vu0_q ones;
        SpreadShotPvars *curve;
        f32 total = 4.0f;

        vector_random_speed(&first, total, total);
        if (vu0_lane_z(first) < 0.0f) {
            second = vu0_scale_z(second, vu0_lit_x(-1.0f));
        }
        vector_random_speed(&second, total, total);
        if (vec_z(second) < 0.0f) {
            second = vu0_scale_z(second, vu0_lit_x(-1.0f));
        }
        front = moby->fC0;
        if (i < vars->target_count && vars->targets[i] != 0) {
            Size *size = moby_get_damage_vars(vars->targets[i]);

            end = vars->targets[i]->position;
            if (size != 0) {
                end = vu0_add_z(end, vu0_load_x(size->aim_height));
            }
        } else {
            vector_random_speed(&end, 5.0f, 10.0f);
            end = vu0_scale_z(end, vu0_lit_x(0.333f));
            end = vu0_add_xyz(end, vu0_add_xyz(moby->position, vu0_scale_xyz(front, vu0_lit_x(15.0f))));
        }
        dir = vu0_sub_xyz(end, moby->position);
        /* FAKEMATCH: no code. The disc's first scheduler has one more insn between the vsub.xyz and the vmul of the length, so local-alloc sees
         * the register of the moby's place die before the squares are born; cse and gcse remove every plain copy of dir. */
        __asm__("" : "=j"(dir) : "0"(dir));
        ones = vu0_ones();
        q = measure(dir, ones);
        ones = vu0_ones();
        step = resize(&dir, 0.3f, &ones, q);
        p0 = vu0_add_xyz(moby->position, step);
        p1 = vu0_add_xyz(vu0_lerp_acc(moby->position, end, vu0_const_x(0x3EAA7EFA), acc), first);
        p2 = vu0_lerp_acc(moby->position, end, vu0_const_x(0x3F2A7EFA), acc);
        put(&p3, same(end));
        p2 = vu0_add_xyz(p2, second);
        curve = (SpreadShotPvars *)((u8 *)vars + i * sizeof(SpreadCurve));
        last = p0;
        *(vu0_q *)&curve->curves[0].points[0] = last;
        total = 0.0f;
        for (j = 1; j < vars->point_count; j++) {
            f32 t = (f32)j / (f32)(vars->point_count - 1);

            point = bezier_point(p0, p1, p2, p3, t * t);
            total += length_of(vu0_sub_xyz(point, last), vu0_ones());
            *(vu0_q *)&curve->curves[0].points[j] = point;
            *(vu0_q *)&curve->curves[0].points[j] = vu0_set_w(point, vu0_w_float(total));
            last = point;
        }
        one = 1.0f;
        {
            f32 length = ((f32 *)&vars->curves[i].points[vars->point_count - 1])[3];

            set_w(&vars->curves[i].points[0], one / length);
        }
    }
}
