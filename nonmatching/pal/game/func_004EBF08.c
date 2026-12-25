/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 256/764 (76 words differ).
 * Check: python3 tools/check_func.py --version pal func_004EBF08 nonmatching/pal/game/func_004EBF08.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xC];
    u8 count;
} Model;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Model *model;
    u8 pad28[8];
    u8 alpha, f31;
    s16 f32;
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q matrix[3];
    vu0_q rotation;
} Object;

typedef struct {
    u8 pad0[8];
    s16 item;
    u8 padA[0xAE];
    Object *preview;
} Menu;

typedef struct {
    f32 scale;
    s32 f4, f8, fC;
} Item;

extern Menu D_00327A60;
extern Item D_003DB5A8[];
extern void func_004EBEA8(Object *, s32);
extern void func_00453CB8(vu0_q *, vu0_q *, vu0_q *);
extern void func_004740D0(Object *, s32, f32);
extern void func_00470FD0(Object *);

static __inline__ vu0_q times_x(vu0_q v, vu0_q by) {
    vu0_q r;

    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(r) : "j"(v), "j"(by));
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ vu0_q sin_cos(f32 angle) {
    vu0_q vf15;

    return vu0_c60_apart_vf(angle * 0.5f, vf15);
}

static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, vu0_q lanes) {
    *quat = vu0_sub_y_w(times_x(axis, lanes), vu0_clear(), lanes);
}

static __inline__ vu0_q vu0_cross_to2(const vu0_q *m) {
    vu0_q a = m[2], b = m[1];

    return vu0_cross_xyz(b, a, b);
}

/* Prepares a menu object for its preview: size, place, turn and animation. */
Object *func_004EBF08(s32 id, s32 anim, Object *object) {
    vu0_q saved[2];
    vu0_q lean, turn, both;
    vu0_q x, y, z;
    vu0_q side, front;
    vu0_q cross, cross2, ones, weight, sum, sum2;
    vu0_q *m, *row, *v;
    vu0_q lanes1, lanes2;
    s32 vf15, item;
    u64 none, one;

    if (object == 0) {
        object = D_00327A60.preview;
    }
    m = object->matrix;
    func_004EBEA8(object, id);
    object->flags &= 0xFFBC;
    lanes1 = vu0_c60_apart(-2.0071287f * 0.5f, vf15);
    item = D_00327A60.item;
    object->alpha = 0xFF;
    object->f32 = 0x20;
    object->f31 = 1;
    object->scale *= D_003DB5A8[item].scale;
    none = vu0_pair_const(0, 0);
    one = vu0_pair_const(0x3F800000, 0);
    z = vu0_pack(none, one);
    lanes2 = vu0_c60_apart(-0.34906584f * 0.5f, vf15);
    y = vu0_pack(vu0_pair_const(0, 0x3F800000), none);
    object->position = vu0_pack(vu0_pair_const(0x40A00000, 0x40A00000), vu0_pair_const(0x44610000, 0x3F800000));
    object->flags |= 0x100;
    object->rotation = vu0_zero_q();
    x = vu0_pack(one, none);
    m[0] = z;
    axis_quat(&lean, y, lanes2);
    axis_quat(&turn, z, lanes1);
    do {
        func_00453CB8(&both, &lean, &turn);
    } while (0);
    m[1] = vu0_spin_back(x, vu0_scale(both, vu0_root2_x()));
    row = object->matrix;
    cross = vu0_cross_xyz(m[1], z, m[1]);
    ones = vu0_ones();
    weight = vu0_copy(ones);
    sum = vu0_sum_scheduled_xyz(vu0_mul(cross, cross), ones);
    side = cross;
    v = &side;
    if (vu0_begin_normalize(sum, saved)) {
        *v = vu0_apply_unit_xyz(v);
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        side = saved[1] = zero;
    }
    m[2] = side;
    cross2 = vu0_cross_to2(row);
    sum2 = vu0_reduce_scheduled_xyz(vu0_mul(cross2, cross2), weight);
    front = cross2;
    v = &front;
    if (vu0_begin_normalize(sum2, saved)) {
        *v = vu0_apply_unit_xyz(v);
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        front = saved[1] = zero;
    }
    row[0] = front;
    if (anim >= 0) {
        func_004740D0(object, anim, 0.0f);
    } else if (object->model != 0 && object->model->count >= 2) {
        func_004740D0(object, 1, 0.0f);
    }
    if (!(object->flags & 4)) {
        func_00470FD0(object);
    }
    return object;
}
