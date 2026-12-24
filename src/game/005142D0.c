/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x230];
    f32 f2E0;
    u8 pad2E4[0x22E0];
    f32 f25C4;
} Type1;

extern f32 D_0021DDF4;
extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_00477C98(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern void func_00492D80(vu0_q *, vu0_q *, s32, s32);
extern void func_00414EC8(f32, f32, vu0_q *, s32, s32);
extern void func_00493040(vu0_q *, f32 *, s32, f32, f32);

/* Writes a vector through its address. */
static __inline__ void put(vu0_q *place, vu0_q v) {
    *place = v;
}

/* Spawns the flash, ripples and drops of a splash at the hero. */
void func_005142D0(Type1 *p, s32 ripples, s32 drops, s32 flash) {
    s32 i;

    if (flash) {
        vu0_q place = p->pos;

        place = vu0_set_z(place, vu0_load_x(p->f2E0));
        func_00414EC8(2.25f, 1.025f, &place, 3, 0);
    }
    if (ripples > 0) {
        do {
            vu0_q place;
            vu0_q offset;

            offset = func_00477C98(-0.3f, 0.3f);
            place = vu0_add_xyz(p->pos, offset);
            place = vu0_set_z(place, vu0_load_x(p->f2E0));
            func_00493040(&place, &p->f2E0, -1, func_004725D8(0.3f, 0.6f), 5250.0f);
        } while (--ripples != 0);
    }
    for (i = 0; i < drops; i++) {
        f32 way[2];
        vu0_q velocity;
        vu0_q start;
        f32 angle, speed, rise, x, y, dx, dy;
        vu0_q lanes;
        s32 vf15;
        s32 color, life;

        angle = func_00472690();
        speed = func_004725D8(D_0021DDF4 * 0.0f * p->f25C4, D_0021DDF4 * 3.0f * p->f25C4);
        lanes = vu0_call_c60(angle, vf15);
        x = vec_x(lanes);
        y = vec_x(__builtin_prot3w(lanes));
        way[0] = x;
        way[1] = y;
        y *= speed;
        x *= speed;
        rise = func_004725D8(D_0021DDF4 * 3.0f * p->f25C4, D_0021DDF4 * 8.0f * p->f25C4);
        put(&velocity, vu0_join(vu0_xy_mixed(y, x), vu0_z_float_q(rise)));
        start = p->pos;
        dx = vec_x(velocity) * 8.0f;
        dy = vec_y(velocity) * 8.0f;

        put(&start, vu0_add_x(start, vu0_float_x(dx)));
        put(&start, vu0_add_y(start, vu0_float_x(dy)));
        rise = func_004725D8(0.0f, 0.2f);
        put(&start, vu0_set_z(start, vu0_float_x(p->f2E0 - rise)));
        color = func_00472560(2);
        life = func_00472590(90, 120);
        func_00492D80(&start, &velocity, color, life);
    }
}
