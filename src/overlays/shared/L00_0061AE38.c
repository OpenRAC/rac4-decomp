/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

typedef struct {
    Moby *moby;
    f32 size;
    f32 start;
    s16 fade;
    s16 life;
    f32 length;
    u8 joint;
    u8 pad15;
    u8 alpha;
    u8 axis;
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

extern s32 func_00453508(s16 *);
extern void func_0046C880(Moby *, s32, vu0_q *);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern void func_00490AC8(Particle *);

/* *src scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q vu0_resize_at(vu0_q *src, f32 length) {
    vu0_q v, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    v = *src;
    r = vu0_copy(v);
    product = vu0_square(r);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}

/* Stays on a joint of its object, some length along one of the joint's axes if it has one; its size goes from one
 * value to another over its life and it fades out at the end. Frees itself with the object. */
void func_L00_0061AE38(Particle *p) {
    vu0_q matrix[4];
    Vars *vars = &p->vars;
    Moby *moby;
    s32 life, fade;

    if (func_00453508(&p->life) || !(moby = p->vars.moby) || moby->state == 0xFE || moby->state == 0xFD) {
        func_00490AC8(p);
        return;
    }
    if (vars->length != 0.0f) {
        vu0_q offset;
        func_0046C880(moby, vars->joint, matrix);
        offset = vu0_resize_at(&matrix[vars->axis], vars->length);
        p->position = vu0_add_xyz(matrix[3], offset);
    } else {
        func_0046C978(moby, vars->joint, &p->position);
    }
    life = p->life;
    p->size = vars->start + (vars->size - vars->start) * ((f32)life / (f32)vars->life);
    fade = vars->fade;
    if (life < fade) {
        p->color = (p->color & 0xFFFFFF) | ((s32)((f32)vars->alpha * (f32)life / (f32)fade) << 24);
    }
}
