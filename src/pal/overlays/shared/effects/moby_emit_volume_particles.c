/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q quad;
    struct {
        f32 x, y, z, w;
    } f;
} Point;

typedef struct {
    Point center;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0xD4];
    u8 *texture;
} Textures;

extern s32 moby_collect_volumes(void *, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 D_00222C50;
extern Textures particle_texture_table;

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "=j"(v) : "0"(v));
    return v;
}

static __inline__ void set_w_one(vu0_q *v) {
    __asm__("vmove.w %0, $vf0" : "=j"(*v) : "0"(*v));
}

static __inline__ void move_xyz(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

static __inline__ void add_x(vu0_q *v, f32 d) {
    *v = vu0_add_x(*v, vu0_float_x(d));
}

static __inline__ void add_y(vu0_q *v, f32 d) {
    *v = vu0_add_y(*v, vu0_float_x(d));
}

static __inline__ void add_z(vu0_q *v, f32 d) {
    *v = vu0_add_z(*v, vu0_float_x(d));
}

/* Spawns two sparks at each of a moby's shape points, a small one and a glow six times its size; a shape with two ends has
 * them at a random place between the ends. Returns 0 when there are no shapes. */
s32 moby_emit_volume_particles(void *moby, s32 color, s32 glow) {
    vu0_q position, second, point;
    s32 shape_count = moby_collect_volumes(moby, 0);
    Shape *shape;
    s32 i, spin, life;
    u8 *particle;

    if (shape_count == 0) return 0;
    shape = (Shape *)0x70000000;
    for (i = 0; i < shape_count; i++, shape++) {
        if (vec_w(shape->end) == 0.0f) {
            f32 size, glow_size;

            position = shape->center.quad;
            set_w_one(&position);
            vector_random_speed_pal(&second, 0.0f, vu0_load_f(&shape->center.f.w));
            move_xyz(&position, second);
            spin = rand_range_signed_pal(2.0f, 5.0f);
            size = rand_range_pal(0.7f, 1.0f) * vu0_load_f(&shape->center.f.w);
            func_L00_0061AB40(&position, &D_00222C50, (rand_int_pal(10, 15) * 5 + 2) / 6, color, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
            spin = -(spin * 2);
            life = rand_int_pal(10, 15);
            glow_size = size * 6.0f;
            particle = func_L00_0061AB40(&position, &D_00222C50, (life * 5 + 2) / 6, glow, spin, 0x30, 0x30, glow_size * 210000.0f, 4200.0f, -0.0012f, 0);
        } else {
            f32 size, reach, glow_size;
            s32 acc;

            vu0_q to = with_w_one(shape->end);
            vu0_q from = shape->center.quad;
            f32 t = rand_range_pal(0.0f, 1.0f);

            point = vu0_lerp_acc(with_w_one(from), to, vu0_float_x(t), acc);
            /* FAKEMATCH: no instruction. The disc has vmsubax in front of the lqc2 of the end point. Both have the same
             * priority in sched2, which then takes the one that more instructions depend on: without this reader of ACC
             * (kept in LO, which the division by 6 below sets again) that is the lqc2, 11 against 10. */
            __asm__("" : "+m"(point) : "l"(acc));
            reach = -vu0_load_f(&shape->center.f.w) * 0.4f;
            add_x(&point, rand_range_pal(-reach, reach));
            add_y(&point, rand_range_pal(-reach, reach));
            add_z(&point, rand_range_pal(-reach, reach));
            spin = rand_range_signed_pal(2.0f, 5.0f);
            size = rand_range_pal(0.7f, 1.0f) * vu0_load_f(&shape->center.f.w);
            func_L00_0061AB40(&point, &D_00222C50, (rand_int_pal(10, 15) * 5 + 2) / 6, color, spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
            spin = -(spin * 2);
            life = rand_int_pal(10, 15);
            glow_size = size * 6.0f;
            particle = func_L00_0061AB40(&point, &D_00222C50, (life * 5 + 2) / 6, glow, spin, 0x30, 0x30, glow_size * 210000.0f, 4200.0f, -0.0012f, 0);
        }
        if (particle != 0) particle[2] = *particle_texture_table.texture;
    }
    return 1;
}
