/* Not matching yet: BYTES 202/636 (71 words differ) (tools/try_func.py func_L01_00430050 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Target;

typedef struct {
    u8 pad0[0xB8];
    Target *target;
} Moby;

typedef struct {
    u8 pad0[0xC];
    s32 count;
    u8 pad10[8];
    f32 radius;
    f32 height;
    s32 unk20;
    u8 pad24[4];
    f32 extraRadius;
    f32 extraHeight;
    u8 pad30[8];
    Target *targets[6];
    s32 used[4];
    f32 radii[2];
    f32 heights[2];
} Vars;

typedef struct {
    f32 x0;
    f32 y0;
    f32 z0;
    f32 radius;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 kind;
} Shape;

extern s32 func_0046C590(Target *, s32);
extern s32 D_00222D14;
extern s32 D_0021DDB8;

/* The squared distance between two points in the plane. */
typedef struct {
    vu0_q q;
} Vector;
static __inline__ f32 fmax2(f32 a, f32 b) { return b > a ? b : a; }
static __inline__ f32 flat_square(vu0_q point, vu0_q center, vu0_q *saved) {
    vu0_q offset = vu0_sub_xyz(point, center);

    *saved = vu0_sum_xy(vu0_mul(offset, offset));
    return vu0_read_x(*saved);
}

/* Measures how far the target's shapes reach from its position, and keeps the largest radius
   and height of the parts. */
void func_L01_00430050(Moby *moby, Vars *vars) {
    vu0_q sum[1];
    vu0_q center;
    Target *target;
    Shape *shape;
    s32 part;
    s32 count;
    s32 i;
    f32 maxRadius;
    f32 maxHeight;
    f32 extent;
    f32 reach;

    part = (D_0021DDB8 + (((s32)moby - D_00222D14) >> 8)) % (vars->count + 2);
    if (part < vars->count) {
        if (vars->used[part] == 0) {
            return;
        }
        target = vars->targets[part];
        if (target == 0) {
            return;
        }
    } else {
        if (part != vars->count || vars->unk20 == 0) {
            return;
        }
        target = moby->target;
    }
    count = func_0046C590(target, 0);
    center = moby->target->pos;
    maxRadius = 0.010000001f;
    maxHeight = 0.1f;
    shape = (Shape *)0x70000000;
    for (i = 0; i < count; i++, shape++) {
        vu0_q at = vu0_from_quad(center);
        if (shape->kind == 0.0f) {
            vu0_q ball;
            f32 radius;

            extent = flat_square(*(vu0_q *)shape, at, sum);
            ball = *(vu0_q *)shape;
            radius = vec_w(ball);
            extent = extent + radius * radius;
            reach = fabs_asm(vec_z(ball) - vec_z(at)) + radius;
        } else {
            vu0_q ball;
            f32 radius;

            extent = flat_square(*(vu0_q *)shape, at, sum);
            ball = *(vu0_q *)shape;
            radius = vec_w(ball);
            extent = extent + radius * radius;
            reach = fabs_asm(vec_z(ball) - vec_z(at)) + radius;
            maxHeight = fmax2(maxHeight, reach);
            maxRadius = fmax2(maxRadius, extent);
            extent = flat_square(((vu0_q *)shape)[1], at, sum);
            radius = shape->radius;
            extent = extent + radius * radius;
            reach = fabs_asm(shape->z1 - vec_z(at)) + radius;
        }
        maxRadius = fmax2(maxRadius, extent);
        maxHeight = fmax2(maxHeight, reach);
    }
    maxRadius = sqrt_asm(maxRadius);
    if (part < vars->count) {
        vars->radii[part] = maxRadius;
        vars->heights[part] = maxHeight;
    } else {
        vars->extraRadius = maxRadius;
        vars->extraHeight = maxHeight;
    }
    vars->radius = vars->extraRadius;
    vars->height = vars->extraHeight;
    for (i = 0; i < vars->count; i++) {
        vars->radius = fmax2(vars->radius, vars->radii[i]);
        vars->height = fmax2(vars->height, vars->heights[i]);
    }
}
