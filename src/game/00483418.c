/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x120];
    vu0_q direction;
} Owner;

typedef struct {
    u8 pad0[0x68];
    u16 frames;
} Timer;

typedef struct {
    u8 pad0[0x14];
    f32 height;
} Class;

extern Owner *func_004765F0(Moby *);
extern Timer *func_00476660(Moby *);
extern Class *func_00476690(Moby *);
extern void func_00450970(void *, vu0_q *, s32, f32, f32, u32, u32, u32, u32, s32, s32);
extern s32 D_00221288;

/* Copies a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_normalize(&r);
    return r;
}

/* Builds a matrix from a direction, the turned axis and a position. */
static __inline__ void look_along(vu0_q *m, vu0_q direction, vu0_q position) {
    vu0_q forward = unit_of(direction);
    vu0_q side = unit_of(vu0_cross_xyz(forward, vu0_rotated_axis(), forward));

    m[0] = forward;
    m[1] = side;
    m[2] = vu0_cross_xyz(side, forward, side);
    m[3] = position;
}

/* Draws the flash with its matrix. */
static __inline__ void draw(vu0_q *m, f32 part) {
    func_00450970(((u8 *)&D_00221288), m, 8, part, 0.0f, 0x7F808080, 0x7F808080, 0x80808080, 0x80808080, 0x4D, -1);
}

/* Draws the flash behind an object, smaller and further on in its picture for each frame of its timer. The turned axis is also
 * stored behind the matrix, as on the disc; nothing reads it there. */
void func_00483418(Moby *moby) {
    vu0_q m[4];
    vu0_q up[1];
    Owner *owner = func_004765F0(moby);
    Timer *timer = func_00476660(moby);
    Class *cls = func_00476690(moby);

    if (timer != 0 && owner != 0 && cls != 0) {
        vu0_q at, position, target, size, away, back, height;
        f32 part, scale;

        at = moby->position;
        away = vu0_sub_xyz(at, owner->direction);
        part = timer->frames / 6.0f;
        height = vu0_load_x(cls->height);
        up[0] = vu0_rotated_axis();
        back = vu0_scale_xyz(owner->direction, vu0_const_x(0x41200000));
        position = vu0_sub_xyz(vu0_add_z(at, height), back);
        target = vu0_sub_xyz(at, away);
        scale = (1.0f - part) * 3.0f;
        look_along(m, target, position);
        size = vu0_float_x(scale);
        m[0] = vu0_scale_xyz(m[0], size);
        m[1] = vu0_scale_xyz(m[1], size);
        m[2] = vu0_scale_xyz(m[2], size);
        draw(m, part);
    }
}
