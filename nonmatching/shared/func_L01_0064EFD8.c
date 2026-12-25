/* Not matching yet: SIZE ours 672 / disc 668 (tools/try_func.py func_L01_0064EFD8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 count;
    char pad04[0xC];
    vu0_q points[1];
} Spline;

typedef struct {
    char pad00[0x60];
    Spline *spline;
    s32 node;
} Route;

typedef struct {
    char pad00[0xE0];
    vu0_q position;
    char padF0[0x60];
    vu0_q velocity;
} Vars;

static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);
    vu0_q ones = vu0_ones();
    vu0_q sum = vu0_sum_xyz(squares, ones);
    return vu0_sqrt_into(sum, saved, squares);
}

static __inline__ vu0_q distance_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_reduce_xyz(vu0_square(v), vu0_ones());
    return vu0_sqrt(sum, saved);
}

static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    saved[0] = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Return the point along a moving object's route from which it comes within reach of the target, at the object's present speed. */
vu0_q func_L01_0064EFD8(vu0_q target, Vars *vars, f32 radius) {
    Route *route = (Route *)((u8 *)vars + 0x440);
    Spline *spline = route->spline;
    s32 node = route->node;
    vu0_q from = vars->position;
    f32 total = 0.0f;
    f32 speed = vu0_read_x(length_of(vars->velocity));
    vu0_q aim;
    vu0_q last;
    f32 limit;
    
    vu0_q inverse = vu0_float_x(1.0f / speed);

    do {
        vu0_q point = vu0_add_z(spline->points[node], vu0_const_x(0x3F000000));
        vu0_q step = vu0_sub_xyz(point, from);
        f32 length = vu0_read_x(distance_of(step));
        f32 time = length / speed;
        vu0_q velocity;
        vu0_q heading;
        vu0_q offset;
        f32 range;
        f32 cosine;
        f32 along;
        f32 miss;
        f32 reach;
        f32 closing;
        f32 meet;

        velocity = vu0_scale_xyz(step, vu0_float_x(1.0f / time));
        from = vu0_sub_xyz(from, vu0_scale_xyz(velocity, vu0_float_x(total)));
        heading = vu0_scale_xyz(velocity, inverse);
        offset = vu0_sub_xyz(from, vu0_from_quad(target));
        range = vu0_read_x(distance_of(offset));
        offset = vu0_scale_xyz(offset, vu0_float_x(1.0f / range));
        cosine = dot_of(offset, heading);
        limit = 0.99f;
        if (cosine > limit) {
            return from;
        }
        limit = -0.99f;
        if (cosine < limit) {
            return from;
        }
        along = cosine * speed;
        miss = sqrt_asm(speed * speed - along * along);
        reach = 0.0f;
        if (miss < radius) {
            reach = sqrt_asm(radius * radius - miss * miss);
        }
        limit = 0.0f;
        closing = reach - along;
        meet = range / closing;
        if (closing < limit) {
            meet = 100.0f;
        }
        aim = vu0_add_xyz(from, vu0_scale_xyz(velocity, vu0_float_x(meet)));
        
        if (speed * (meet - total) < length) {
            return aim;
        }
        last = vu0_to_quad(aim);
        total += time;
        from = point;
        node++;
    } while (node < spline->count);
    return last;
}
