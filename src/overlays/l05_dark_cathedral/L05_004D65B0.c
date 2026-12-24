/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

extern f32 func_004725D8(f32, f32);
extern void func_00493668(void *, vu0_q *, vu0_q *, void *, s32);

static __inline__ vu0_q lx(vu0_q v, vu0_q x) { __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x)); return v; }
static __inline__ vu0_q ly(vu0_q v, vu0_q x) { __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(x)); return v; }
static __inline__ void set_x(vu0_q *v, f32 f) { *v = lx(*v, vu0_float_x(f)); }
static __inline__ void set_y(vu0_q *v, f32 f) { *v = ly(*v, vu0_float_x(f)); }
static __inline__ void set_z(vu0_q *v, f32 f) { *v = vu0_set_z(*v, vu0_float_x(f)); }

/* Emits one exhaust particle behind a flying shell, with a random velocity backwards. */
void func_L05_004D65B0(u8 *shell, u8 *pvars) {
    vu0_q offset;
    vu0_q velocity;

    set_x(&velocity, func_004725D8(-1.0f, -0.9f) * *(f32 *)(pvars + 8));
    set_y(&velocity, func_004725D8(-0.05f, 0.05f) * *(f32 *)(pvars + 8));
    set_z(&velocity, func_004725D8(-0.05f, 0.05f) * *(f32 *)(pvars + 8));
    offset = vu0_sub_xyz(*(vu0_q *)(shell + 0x10), *(vu0_q *)(pvars + 0x10));
    func_00493668(shell, &offset, &velocity, pvars + 0x30, 1);
}
