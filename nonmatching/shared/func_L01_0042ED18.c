/* Not matching yet: BYTES 56/948 (tools/try_func.py func_L01_0042ED18 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
} Particle;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

f32 D_0022135C = 0;
f32 D_00221360 = 0;
u8 D_00221368 = 0;
s32 D_0022136C = 0;
extern vu0_q D_00221370;
extern u8 *D_00298958[];
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern Particle *func_00493888(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern Particle *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern void func_L01_0042EB40(vu0_q *);
extern void func_L01_0042EC58(vu0_q *);

static __inline__ void add(vu0_q *d, const vu0_q *a, const vu0_q *b) {
    *d = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q get(const vu0_q *v) {
    return *v;
}

static __inline__ vu0_q sum(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(get(a), get(b));
}

static __inline__ void clear(vu0_q *d) {
    *d = 0;
}

static __inline__ s32 higher(f32 z, f32 height) {
    return height + 2.0f < z;
}

/* v with w. */
static __inline__ vu0_q vec_with_w(vu0_q v, f32 w) {
    return vu0_set_w(v, vu0_w_float(w));
}

/* Whether a point is more than 2 above a height. */
static __inline__ s32 is_above(vu0_q *p, f32 height) {
    return height + 2.0f < ((f32 *)p)[2];
}

/* Spawns count sparks and smoke puffs of a fire burst around a point if it is near enough to be seen, and now and
 * then one of two ground effects below it. */
void func_L01_0042ED18(vu0_q position, vu0_q velocity, s32 life, s32 rays, s32 rings, s32 count, s32 size, s32 smoke, f32 ground, f32 radius, f32 spin) {
    vu0_q p, v;
    vu0_q sphere = vec_with_w(position, radius + radius);
    s32 i, kind;
    f32 range;
    Particle *spark;
    const vu0_q *t;
    vu0_q qz;

    range = 128.0f;
    if (size > 64) {
        range = size;
    }
    if (func_0047BDC0(sphere, range, 0) < 0) {
        return;
    }
    if (count > 0) {
        kind = (size >> 5) * 16 + 2;
        for (i = count; i != 0; i--) {
            func_00472798(&p, radius * 0.15f, radius * 0.4f);
            add(&p, &p, &position);
            v = 0;
            v = vu0_add_xyz(D_00221370, *(vu0_q *)&velocity);
            if (smoke == 0 || func_00472560(smoke)) {
                spark = func_00493888(&p, &v, life, 0x808080, func_00472590(-5, 5), D_00221368, 0, 0, D_0022135C * radius * 210000.0f, D_00221360 * radius * 210000.0f, func_004725D8(spin * 0.00027777777f, -0.000555555569f));
                if (spark != 0) {
                    spark->kind = kind;
                    if (smoke == 0 && func_00472560(D_0022136C)) {
                        spark->texture = D_00298958[91][0];
                        spark->render = 0x48;
                    } else {
                        spark->texture = D_00298958[91][4];
                        spark->render = func_00472560(4) ? 0x44 : 0x48;
                    }
                }
            } else {
                Particle *puff;

                radius *= 0.8f;
                puff = func_00494FC8(&p, &v, life, func_00472590(-1, 2), 0x7F407FFF, 0x407FFF, D_00221360 * radius * 210000.0f, D_00221360 * radius * 210000.0f, func_004725D8(spin * 1.5f, spin), 0);
                if (puff != 0) {
                    puff->kind = kind;
                    puff->texture = D_00298958[97][3];
                }
            }
        }
    }
    if (ground == -100000.0f || (u8)is_above(&position, ground)) {
        if (rays != 0 && !func_00472560(10 - rays)) {
            func_L01_0042EC58(&position);
        }
        if (rings != 0 && !func_00472560(20 - rings)) {
            func_L01_0042EB40(&position);
        }
    }
}
