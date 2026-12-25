/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0];
} Moby;

typedef struct {
    u8 pad0[0x2F8];
    s16 f2F8;
    u8 pad2FA[0x25CC - 0x2FA];
    s32 f25CC;
    u8 pad25D0[0x2F10 - 0x25D0];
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

extern s32 D_0021DE3C;
extern s32 D_0021EEA8;
extern s32 D_0021EEAC;
extern Hit D_00239840;
extern vu0_q D_00327B40[][15];
extern s32 D_003DB580[];

extern s32 func_004EB6F0(Moby *, vu0_q *, void *, f32, f32, f32);
extern void func_004EB800(s32, vu0_q *, s32, s32);
extern void func_004EB7E0(s32);
extern void func_004EB098(vu0_q *, vu0_q *, f32);
extern s32 func_00453CE8(s32 *);
extern Hero *func_00511CC0(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445AB0(void);

static inline void scale(vu0_q *out, const vu0_q *in, vu0_q by) {
    *out = vu0_scale_xyz(*in, by);
}

static inline void put(vu0_q *to, const vu0_q *v) {
    *to = *v;
}

s32 func_004EAC90(Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 *out_field, s32 *out_material,
                  Hero *hero, f32 step, vu0_q *ring, s32 size, s32 *counter) STACK_ARGS;

/* Flies a projectile from `from` along dir, ten steps between two tests, until it hits something. Returns 1 on a hit, with the point in
 * out. normal gets the surface's direction, averaged over the last size calls kept in ring. */
s32 func_004EAC90(Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 *out_field, s32 *out_material,
                  Hero *hero, f32 step, vu0_q *ring, s32 size, s32 *counter) {
    Moby owner;
    vu0_q saved[2];
    Vector velocity;
    Vector position;
    Vector start;
    s32 timer;
    vu0_q facing;
    vu0_q average;
    vu0_q sum;
    s32 result;
    s32 path;
    s32 slot;
    s32 j, k;

    if (hero == 0) {
        hero = func_00511CC0(0);
    }
    result = 0;
    if (hero->f25CC == 0x71 || D_0021DE3C != 0) {
        return 0;
    }
    owner.position = from->q;
    path = func_004EB6F0(&owner, 0, 0, 1.0f, 1.0f, 1.0f);
    velocity.q = *dir;
    start.q = from->q;
    position.q = from->q;
    timer = 250;
    while (func_00453CE8(&timer) == 0) {
        start.q = position.q;
        for (j = 0; j < 10; j++) {
            func_004EB800(path, &velocity.q, 0, 0);
            position.q = vu0_add_xyz(position.q, velocity.q);
            owner.position = position.q;
            func_004EB098(&position.q, &velocity.q, step);
        }
        if (coll_test_line(&start.q, &position.q, 0x1002, ignore, 0) != 0) {
            s32 material = func_00445AB0();

            if (D_00239840.f1C > 0 || material != -1) {
                if (out_material != 0) {
                    *out_material = material;
                }
                *out = D_00239840.f20;
                break;
            }
        }
        if (D_0021EEA8 == 0 && D_0021EEAC == 0 && hero->f2F8 == 0 &&
            fabs_asm(vu0_lane_z(from->q) - vu0_lane_z(position.q)) > 20.0f) {
            timer = 0;
            break;
        }
    }
    if (timer != 0) {
        scale(&facing, &D_00239840.f40, vu0_const_x(0x3A800000));
        vu0_normalize_in(&facing, saved);
        *normal = facing;
        if (out_field != 0) {
            *out_field = D_00239840.f18;
        }
        result = 1;
        *out = vu0_add_xyz(*out, vu0_scale_xyz(*normal, vu0_const_x(0x3E4CCCCD)));
    }
    slot = hero->f2F10;
    if (ring == 0) {
        ring = D_00327B40[slot];
    }
    if (size == 0) {
        size = 15;
    }
    if (counter == 0) {
        counter = &D_003DB580[slot];
    }
    ++*counter;
    put(&ring[*counter % size], normal);
    sum = vu0_zero_r();
    for (k = 0; k < size; k++) {
        vu0_q next = vu0_add_xyz(sum, ring[k]);

        sum = next;
    }
    average = sum;
    vu0_normalize_in(&average, saved);
    *normal = average;
    func_004EB7E0(path);
    return result;
}
