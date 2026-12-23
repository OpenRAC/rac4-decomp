/* Not matching yet: BYTES 42/744 (23 words differ) (tools/try_func.py func_00491CC0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s32 color;
    s32 end_color;
    u8 kind;
    u8 frames;
    u8 end;
    u8 life;
    f32 size;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern f32 D_002212E8;
extern f32 D_002212EC;
extern u8 *D_00270944[];
extern s32 func_001633D0(void);
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern Particle *func_00490968(s32);

/* Two floats as the low and high words of a doubleword. */
static __inline__ u64 vu0_pair_f(f32 lo, f32 hi) {
    s32 x = vu0_word(lo);
    s32 y = vu0_word(hi);
    u64 pair;
    __asm__("pextlw %0, %1, %2" : "=r"(pair) : "r"(y), "r"(x));
    return pair;
}

/* A float as the low word of a doubleword, zero above it. */
static __inline__ u64 vu0_low_f(f32 value) {
    s32 lo = vu0_word(value);
    u64 pair;
    __asm__("pextlw %0, %1, %2" : "=r"(pair) : "r"(0), "r"(lo));
    return pair;
}

/* Sets the w lane of *v. */
static __inline__ void vec_set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_upper((u64)vu0_bits(w) << 32));
}

/* Spawns a puff at position moving at velocity plus a random step of a set length, for a number of frames; drops some
 * of them, more and more, while either load figure is above 0.85, 0.9 and 1. */
Particle *func_00491CC0(vu0_q *position, vu0_q *velocity, s32 color, s32 end_color, s32 life, s32 kind, s32 end,
                        s32 frames, f32 size, f32 jitter) {
    Particle *p;
    Vars *vars;
    vu0_q offset;
    u64 xy, zw;
    f32 x, y, z;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < D_002212E8 || 0.85f < D_002212EC) && func_00472560(3) == 0) {
        return 0;
    }
    if ((0.9f < D_002212E8 || 0.9f < D_002212EC) && func_00472560(2) == 0) {
        return 0;
    }
    if ((1.0f < D_002212E8 || 1.0f < D_002212EC) && func_00472560(1) == 0) {
        return 0;
    }
    p = func_00490968(0xB);
    if (p != 0) {
        p->position = *position;
        p->color = color;
        p->kind = 0xA4;
        p->render = func_00472560(100) < 20 ? 0x44 : 0x48;
        p->blend = 0;
        p->size = 0;
        p->angle = func_001633D0();
        p->texture = *D_00270944[0];
        vars = &p->vars;
        x = func_004725D8(-1.0f, 1.0f);
        y = func_004725D8(-1.0f, 1.0f);
        z = func_004725D8(-1.0f, 1.0f);
        offset = vu0_resize(vu0_pack(vu0_pair_f(x, y), vu0_low_f(z)), jitter);
        vars->velocity = vu0_add_xyz(*velocity, offset);
        vec_set_w(&vars->velocity, jitter * 0.75f);
        p->life = life;
        vars->life = life;
        vars->kind = kind;
        vars->size = size;
        vars->color = color;
        vars->end_color = end_color;
        vars->end = end;
        vars->frames = frames;
    }
    return p;
}
