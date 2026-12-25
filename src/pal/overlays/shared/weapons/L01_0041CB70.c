/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 opacity;
    u8 mode;
    u16 distance;
    u16 flags;
    u8 pad36[0x76];
    void *vars;
} Ray;

typedef struct {
    vu0_q pos;
    u8 pad10[0x10];
    vu0_q velocity;
    s32 f30;
    s32 arg;
    s32 time;
    f32 step;
    u8 pad40[0x10];
    vu0_q target;
    f32 value;
} Vars;

extern Ray *func_0046C1F0(s32, s32);
extern void func_L01_0041D468(vu0_q *);

/* A vector scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q size_to(vu0_q v, f32 length) {
    vu0_q r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = v;
    product = vu0_square(r);
    sum = vu0_sum_xyz(product, weight);
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* Spawns a ray moby from muzzle along direction and returns it, or 0 if none was free. */
Ray *func_L01_0041CB70(vu0_q *muzzle, vu0_q *direction, vu0_q *end, s32 arg, f32 angle) {
    Ray *ray = func_0046C1F0(0x1862, 0x80);

    if (ray) {
        Vars *vars;
        ray->opacity = 0xFF;
        ray->state = 0;
        ray->distance = 0xFF;
        ray->mode = 1;
        ray->flags |= 0x41;
        vars = ray->vars;
        vars->velocity = size_to(*direction, 0.16000001f);
        vars->pos = *muzzle;
        ray->pos = *end;
        { vu0_q off = vu0_resize_copy(vars->velocity, -1.5f); vars->target = vu0_add_xyz(*muzzle, off); }
        vars->time = 12;
        vars->step = 0.083333336f;
        vars->arg = arg;
        vars->value = angle;
        func_L01_0041D468(&ray->pos);
    }
    return ray;
}
