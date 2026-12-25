/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

extern s32 D_00222C50;
extern u8 *D_L01_00298BC8[];
extern s32 func_00472E40(s32);
extern f32 func_00472F10(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern u8 *func_00493A18(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_00495728(vu0_q *, vu0_q *, s32, f32);

static inline void set_x(vu0_q *v, f32 value) {
    vu0_q x = vu0_float_x(value);
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
static inline void set_y(vu0_q *v, f32 value) {
    vu0_q x = vu0_float_x(value);
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}
static inline void set_z(vu0_q *v, f32 value) {
    vu0_q x = vu0_float_x(value);
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(*v) : "j"(x));
}

/* Spawns sparks at pos: half the time a large ember at the point, half the time a smaller one jittered
   round it, then a short streak from a random point back to pos. */
void func_L01_0050CCF0(vu0_q *pos, vu0_q *unused, f32 size) {
    vu0_q point;
    vu0_q start;
    vu0_q direction;
    u8 *particle;

    size *= 210000.0f;
    if (func_00472E40(2)) {
        s32 spin = (s32)func_00472F10(1.0f, -1.0f);
        particle = func_00493A18(pos, (vu0_q *)&D_00222C50, 12, 6, 0x204090, spin, size * 6.0f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) particle[2] = D_L01_00298BC8[0][1];
    }
    set_x(&point, vu0_lane_x(*pos) + func_00472F10(0.0f, 0.04f));
    set_y(&point, vu0_lane_y(*pos) + func_00472F10(0.0f, 0.04f));
    set_z(&point, vu0_lane_z(*pos) + func_00472F10(0.0f, 0.04f));
    if (func_00472E40(2)) {
        s32 spin = (s32)func_00472F10(1.0f, -1.0f);
        particle = func_00493A18(&point, (vu0_q *)&D_00222C50, 12, 127, 0x204080, spin, size * 2.4f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (particle) {
            particle[3] = func_00472E40(2) ? 72 : 68;
            particle[2] = D_L01_00298BC8[0][0];
        }
    }
    func_00473078(&start, 0.0375f, 0.22500001f);
    start = vu0_add_xyz(start, *pos);
    direction = vu0_sub_xyz(*pos, start);
    direction = vu0_resize_copy(direction, 0.01875f);
    func_00495728(&start, &direction, 12, 1.0f);
}
