/* Not matching yet: BYTES 65/1128 (52 words differ) (tools/try_func.py func_L01_00635CA8 --diff). Not part of the build. */
/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0];
} Moby;

typedef struct {
    u8 pad0[0x2CD0];
    vu0_q f2CD0;
    u8 pad2CE0[0x230];
    s32 f2F10;
} Hero;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
} Hit;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef void (*Callback)(s32);

extern s32 D_0021DDB4;
extern s32 D_0021DE10;
extern Hit D_00242340;
extern vu0_q D_00356C00[][15];
extern s32 D_003BB480[];

extern s32 func_004EA7C0(Moby *, vu0_q *, void *, f32, f32, f32);
extern void func_004EA8D0(s32, vu0_q *, s32, s32);
extern void func_004EA8B0(s32);
extern void func_L01_00636720(Hero *, vu0_q *, vu0_q *, f32);
extern s32 func_004534D0(s32 *);
extern Callback *func_0046D428(s32, s32, s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445488(void);

static inline void scale(vu0_q *out, const vu0_q *in, vu0_q by) {
    *out = vu0_scale_xyz(*in, by);
}

static inline void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}
static inline s32 is_beyond(f32 a, f32 b, f32 limit) {
    return fabs_asm(a - b) > limit;
}
static inline s32 is_beyond2(const Vector *a, const Vector *b, f32 limit) {
    return fabs_asm(a->f[2] - b->f[2]) > limit;
}
static inline void unit_to(vu0_q *out, const vu0_q *in, vu0_q *saved) {
    vu0_q r = *in;
    s32 acc;
    vu0_normalize_sum_in(&r, saved, vu0_sum_acc(vu0_mul(r, r), vu0_ones(), acc));
    *out = r;
}
static inline void keep_normal(s32 slot, const vu0_q *normal) {
    s32 count = ++D_003BB480[slot];
    D_00356C00[slot][count % 15] = *normal;
}
static inline vu0_q mean_of(const vu0_q *ring) {
    vu0_q sum = vu0_zero_r();
    s32 k;
    for (k = 0; k < 15; k++) {
        vu0_q next = vu0_add_xyz(sum, ring[k]);
        sum = next;
    }
    return sum;
}
static inline void mean_of_to(vu0_q *out, s32 slot) {
    *out = mean_of(D_00356C00[slot]);
}
static inline vu0_q mean_with(s32 slot, const vu0_q *normal) {
    keep_normal(slot, normal);
    return mean_of(D_00356C00[slot]);
}
static inline void mean_to(vu0_q *out, s32 slot, const vu0_q *normal) {
    keep_normal(slot, normal);
    *out = mean_of(D_00356C00[slot]);
}
static inline s32 *count_of(s32 slot) {
    return &D_003BB480[slot];
}
static inline vu0_q *ring_of(s32 slot) {
    return D_00356C00[slot];
}

s32 func_L01_00635CA8(Hero *hero, Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 keep_end,
                      s32 *out_field, f32 step, s32 *out_material, s32 skip_steps) STACK_ARGS;

/* Flies a projectile from from along dir and tests its path for a hit, ten steps at a time. On a hit it returns 1, with the point in
 * out, and the surface's direction, averaged over the hero's last 15 calls, in normal; keep_end asks for the last position on a miss. */
s32 func_L01_00635CA8(Hero *hero, Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 keep_end,
                      s32 *out_field, f32 step, s32 *out_material, s32 skip_steps) {
    Moby owner;
    vu0_q saved[2];
    Vector velocity;
    Vector position;
    Vector start;
    s32 timer;
    vu0_q facing;
    vu0_q average;
    vu0_q sum;
    s32 result = 0;
    s32 path;
    s32 slot, count, acc;
    s32 i, j, k;

    if (D_0021DDB4 != 0) {
        return 0;
    }
    owner.position = from->q;
    path = func_004EA7C0(&owner, 0, 0, 1.0f, 1.0f, 1.0f);
    velocity.q = *dir;
    position.q = from->q;
    start.q = position.q;
    for (i = 0; i < skip_steps; i++) {
        func_004EA8D0(path, &velocity.q, 0, 0);
        position.q = vu0_add_xyz(position.q, velocity.q);
        owner.position = position.q;
        func_L01_00636720(hero, &position.q, &velocity.q, step);
    }
    timer = 300;
    while (func_004534D0(&timer) == 0) {
        s32 flags;
        Callback *callback;

        start.q = position.q;
        for (j = 0; j < 10; j++) {
            func_004EA8D0(path, &velocity.q, 0, 0);
            position.q = vu0_add_xyz(position.q, velocity.q);
            owner.position = position.q;
            func_L01_00636720(hero, &position.q, &velocity.q, step);
        }
        flags = 0x1000;
        if (D_0021DE10 == 0x30) {
            flags = 0;
        }
        callback = func_0046D428(0x260A, 0, 4);
        if (callback != 0) {
            (*callback)(0);
        }
        if (func_00441088(&start.q, &position.q, flags | 2, ignore, 0) != 0) {
            s32 material = func_00445488();

            if (D_00242340.f1C > 0 || material != -1) {
                if (out_material != 0) {
                    *out_material = material;
                }
                *out = D_00242340.f20;
                goto done;
            }
        }
        if (callback != 0) {
            (*callback)(1);
        }
        if (fabs_asm(vu0_load_f(&from->f[2]) - vu0_load_f(&position.f[2])) > 20.0f) {
            timer = 0;
            break;
        }
    }
done:
    if (timer != 0) {
        scale(normal, &D_00242340.f40, vu0_const_x(0x3A800000));
        facing = *normal;
        vu0_normalize_sum_in(&facing, saved, vu0_sum_acc(vu0_mul(facing, facing), vu0_ones(), acc));
        *normal = facing;
        if (out_field != 0) {
            *out_field = D_00242340.f18;
        }
        start.q = vu0_sub_xyz(*out, hero->f2CD0);
        start.q = vu0_scale_xyz(start.q, vu0_const_x(0x3F70A3D7));
        result = 1;
        *out = vu0_add_xyz(start.q, hero->f2CD0);
    } else if (keep_end != 0) {
        *out = position.q;
    }
    slot = hero->f2F10;
    count = ++D_003BB480[slot];
    D_00356C00[slot][count % 15] = *normal;
    sum = vu0_zero_r();
    for (k = 0; k < 15; k++) {
        vu0_q next = vu0_add_xyz(sum, D_00356C00[slot][k]);

        sum = next;
    }
    average = sum;
    vu0_normalize_sum_in(&average, saved, vu0_sum_acc(vu0_mul(average, average), vu0_ones(), acc));
    *normal = average;
    func_004EA8B0(path);
    return result;
}
