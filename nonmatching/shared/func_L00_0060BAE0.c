/* Not matching yet: BYTES 17/788 (5 words differ) (tools/try_func.py func_L00_0060BAE0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    f32 f[4];
} Gravity;

typedef struct {
    vu0_q velocity;
    u32 end_color;
    u32 color;
    s16 length;
    s16 kind;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern Gravity D_0021ECD8;
extern f32 D_002222C8;
extern vu0_q D_0022C9C0[];
extern s32 func_00453508(s16 *);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00490AC8(Particle *);
extern u32 func_L00_005E8EE8(u32, u32, f32);
extern void func_L00_0060B928(vu0_q *, vu0_q *, s32, s32, f32, s32, s32);

/* The length of v. */
static __inline__ f32 vu0_length(vu0_q v) {
    vu0_q product, weight, sum, root;
    vu0_q saved[2];

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(weight));
    __asm__("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    saved[1] = root;
    return vu0_read_x(root);
}

/* A quadword whose x lane is a float in memory. */
#define vu0_load_x(value)                                 \
    __extension__({                                       \
        vu0_q x_;                                         \
        __asm__("lw %0, %1" : "=r"(x_) : "m"(value));     \
        x_;                                               \
    })

/* A quadword whose x lane is a constant float's word. */
#define vu0_const_x(word)                                 \
    __extension__({                                       \
        vu0_q x_;                                         \
        __asm__("li %0, %1" : "=r"(x_) : "i"(word));      \
        x_;                                               \
    })

/* Moves and falls by its kind's gravity while its colour goes from one to the other, fading at the end of its life and
 * near the camera. Frees itself below its floor; there kind 1 leaves a wide flat puff that spreads level. */
void func_L00_0060BAE0(Particle *p) {
    Gravity gravity;
    Vars *vars = &p->vars;
    s32 alpha, color, end, life, below;
    f32 distance, size, floor;
    vu0_q velocity;
    vu0_q *position;

    gravity = D_0021ECD8;
    if (vars->kind == 3 && D_002222C8 > 0.95f) {
        func_00453508(&p->life);
    }
    if (func_00453508(&p->life)) {
        goto destroy;
    }
    p->color = func_L00_005E8EE8(vars->color, vars->end_color, (f32)p->life / (f32)vars->length);
    alpha = (s32)p->color >> 24;
    distance = vu0_length(vu0_sub_xyz(p->position, D_0022C9C0[0]));
    if (p->life < 6) {
        alpha = alpha * p->life / 6;
    }
    if (distance < 4.0f) {
        goto destroy;
    }
    if (distance < 8.0f) {
        alpha = (s32)((f32)alpha * (distance - 4.0f) * 0.25f);
    }
    p->color = (alpha << 24) | (p->color & 0xFFFFFF);
    position = &p->position;
    p->position = vu0_add_xyz(p->position, vars->velocity);
    velocity = vu0_sub_z(vars->velocity, vu0_load_x(gravity.f[vars->kind]));
    floor = vec_w(velocity);
    vars->velocity = velocity;
    below = ((Vec4 *)&p->position)->z < floor;
    if ((u8)below) {
        if (vars->kind == 1) {
            color = func_L00_005E8EE8(0x7F000000, 0x7F182030, func_004725D8(0.25f, 1.0f));
            end = func_L00_005E8EE8(0, 0x5F5F5F, func_004725D8(0.5f, 1.0f));
            vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0));
            size = func_004725D8(200000.0f, 300000.0f);
            life = func_00472590(90, 150);
            func_L00_0060B928(position, &vars->velocity, color, end, size, life, 3);
        }
        goto destroy;
    }
    goto moved;
destroy:
    func_00490AC8(p);
    return;
moved:
    p->angle++;
}
