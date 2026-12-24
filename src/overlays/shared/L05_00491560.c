/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x260];
    f32 f260;
    u8 pad264[0xC];
    vu0_q f270;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
} Object;

static __inline__ vu0_q length_first(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(product, vu0_ones()), saved, product);
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();
    vu0_q product = vu0_square(v);
    vu0_q root = vu0_sqrt(vu0_sum_slot_xyz(product, ones, saved), saved);
    return root;
}

static __inline__ vu0_q length_in_place(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_reduce_xyz(vu0_square(v), vu0_ones());

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ vu0_q set_length(vu0_q v, f32 size) {
    vu0_q w = vu0_copy(v);
    vu0_q r = vu0_copy(w);
    f32 len = vu0_read_x(length_first(r));

    if (len > 0.0f) {
        r = vu0_scale_xyz(w, vu0_float_x(size / len));
    }
    return r;
}

static __inline__ vu0_q limit(vu0_q v, f32 size) {
    vu0_q r = vu0_copy(v);
    f32 len = vu0_read_x(length(r));

    if (len > size) {
        r = vu0_scale_xyz(v, vu0_float_x(size / len));
    }
    return r;
}

/* Steers the velocity towards a point, changing it by a limited amount, and moves the object. */
void func_L05_00491560(Object *o, vu0_q target, f32 speed, f32 change) {
    Vars *vars = o->fAC;
    vu0_q a = vu0_sub_xyz(target, o->f10);
    vu0_q b = set_length(a, speed);
    vu0_q c = vu0_sub_xyz(b, vars->f270);
    vu0_q d = limit(c, change);

    o->f10 = vu0_add_xyz(o->f10, vars->f270);
    vars->f270 = vu0_add_xyz(vars->f270, d);
    vu0_store_x(&vars->f260, length_in_place(vars->f270));
}
