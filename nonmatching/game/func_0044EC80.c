/* Not matching yet: BYTES 31/2648 (11 words differ) (tools/try_func.py func_0044EC80 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

/* A ball, or with a radius at the second point the space between two points. */
typedef struct {
    vu0_q from;
    vu0_q to;
} Volume;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 kind;
    s32 color;
} Particle;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Health;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0 - 0x20];
    vu0_q up;
} Moby;

extern u8 *D_00270918[];

extern s32 func_001633D0(void);
extern s32 func_0046C590(void *, s32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern s32 func_00474EC8(void *, s32, void *, s32, f32);
extern Health *func_00476690(Moby *);
extern Particle *func_00493888(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* The vector with w = 1. */
static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Sets w of a point to 1. */
static __inline__ void set_w_one(vu0_q *v) {
    *v = with_w_one(*v);
}

/* Length of a vector. */
static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q with_length(vu0_q v, f32 length) {
    vu0_q r = v;

    if (length == 1.0f) {
        vu0_normalize(&r);
    } else {
        r = vu0_resize(r, length);
    }
    return r;
}

/* Puts a point at an offset from another. */
static __inline__ void place(vu0_q *out, vu0_q offset, const vu0_q *from) {
    *out = vu0_add_xyz(offset, *from);
}

/* Dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Adds to the height of a vector in memory. */
static __inline__ void raise(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* A flame, or smoke where it grows; which texture and tint it has depends on the kind of fire. */
static __inline__ void emit(vu0_q pos, const vu0_q *drift, s32 life, f32 size, f32 end, s32 kind, s32 tint) {
    vu0_q speed = *drift;
    Particle *particle;
    s32 alpha;
    f32 turn;

    if (end < size) {
        alpha = 0x7F;
        turn = func_004725D8(15.0f, 25.0f) * 0.00027777778f;
        raise(&speed, func_004725D8(1.0f, 6.0f) * 0.016666668f);
    } else {
        alpha = 0x40;
        turn = func_004725D8(-4.0f, -10.0f) * 0.00027777778f;
    }
    particle = func_00493888(&pos, &speed, life, 0x808080, func_00472590(-2, 4), alpha, 0, size * 3.0f * 210000.0f, end * 3.0f * 210000.0f, turn, 0);
    if (particle != 0) {
        switch (kind) {
        case 0:
            if (tint != 0) {
                particle->color = tint;
                particle->texture = D_00270918[0x61][3];
                particle->kind = func_00472560(4) ? 0x44 : 0x48;
            } else if (func_00472560(3)) {
                particle->color = 0x7F407FFF;
                particle->texture = D_00270918[0x61][3];
                particle->kind = func_00472560(4) ? 0x44 : 0x48;
            } else {
                particle->texture = D_00270918[0x5B][4];
                particle->kind = 0x48;
            }
            break;
        case 1:
            particle->color = tint;
            particle->texture = D_00270918[0x61][3];
            break;
        case 2:
            particle->texture = D_00270918[0x5B][4];
            particle->kind = 0x48;
            break;
        }
    }
}

/* Lets a moby burn: flames and smoke out of its volumes, or else from up to eight points inside it, each only by a chance. */
void func_0044EC80(s32 unused, Moby *moby, vu0_q drift, s32 mask, s32 tint, f32 chance, s32 kind) {
    vu0_q points[8];
    vu0_q pos;
    s32 count = func_0046C590(moby, 0);

    if (count != 0) {
        Volume *volume = (Volume *)0x70000000;
        s32 i;

        for (i = 0; i < count; i++, volume++) {
            if (chance >= 1.0f || func_004725D8(0.0f, 1.0f) < chance) {
                if (vec_w(volume->to) == 0.0f) {
                    vu0_q offset;

                    pos = volume->from;
                    set_w_one(&pos);
                    func_00472798(&offset, 0.0f, vec_w(volume->from));
                    pos = vu0_add_xyz(pos, offset);
                } else {
                    vu0_q from, to;
                    f32 x, y, z, spread, t;

                    to = with_w_one(volume->to);
                    from = volume->from;

                    t = func_004725D8(0.0f, 1.0f);
                    spread = ((f32 *)&volume->from)[3] * 0.4f;
                    pos = vu0_lerp_xyz(with_w_one(from), to, vu0_float_x(t));
                    x = func_004725D8(-spread, spread);
                    y = func_004725D8(-spread, spread);
                    z = func_004725D8(-spread, spread);
                    pos = vu0_add_xyz(pos, vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z)));
                }
                if (func_001633D0() & 4) {
                    emit(pos, &drift, func_00472590(10, 20), vu0_lane_w(volume->from) * 0.8f, vu0_lane_w(volume->from) * 0.2f, kind, tint);
                } else {
                    emit(pos, &drift, func_00472590(10, 20), vu0_lane_w(volume->from) * 0.9f, vu0_lane_w(volume->from) * 2.0f, kind, tint);
                }
            }
        }
    } else {
        Health *health = func_00476690(moby);
        s32 number;
        s32 k;
        s32 i;

        if (health != 0 && health->f14 > 5.0f) {
            return;
        }
        for (k = 7; k != -1; k--) {
        }
        number = func_00474EC8(moby, 8, points, mask, 6.0f);
        if (number != 0) {
            for (i = 0; i < number; i++) {
                if (chance >= 1.0f || func_004725D8(0.0f, 1.0f) < chance) {
                    vu0_q away;
                    f32 rise;
                    s32 extra;

                    away = vu0_sub_xyz(*(points + i), moby->position);
                    length_of(away);
                    away = vu0_scale_xyz(away, vu0_lit_x(0.8f));
                    *(points + i) = vu0_add_xyz(away, moby->position);
                    rise = dot(with_length(away, 1.0f), moby->up);
                    extra = rise * rise * rise * rise * rise * rise * 20.0f;
                    {
                    s32 j;
                    for (j = 0; j < 1; j++) {
                        if (func_001633D0() & 4) {
                            emit(*(points + i), &drift, func_00472590(10, 20) + extra, 0.2f, 0.1f, kind, tint);
                        } else {
                            emit(*(points + i), &drift, func_00472590(10, 20) + extra, 0.3f, 1.0f, kind, tint);
                        }
                    }
                    }
                }
            }
        }
    }
}
