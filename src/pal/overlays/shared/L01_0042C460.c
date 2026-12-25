/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x10]; vu0_q q10; u8 b20; u8 pad21[0x49]; u16 h6A; u8 pad6C[0x40]; void *vars; u8 padB0[0xE]; u8 bBE; } Obj;
typedef struct { vu0_q q0; u8 pad10[0x60]; vu0_q q70; u8 pad80[0x10]; vu0_q q90; u8 padA0[8]; s32 wA8; f32 radius; } Vars;

extern s32 D_00222B9C;
extern void func_L01_0042C160(void *);
extern void func_L01_0042C3A0(void *);
extern void func_L01_0042C5B0(void *);
extern void func_00449A28(s32 *, void (*)(void *), void *);
extern void func_0046C6B0(void *);

static __inline__ s32 first_run(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* Keeps an object inside the radius of its anchor point and queues its draw. */
void func_L01_0042C460(Obj *object) {
    Vars *vars = object->vars;
    vu0_q pos;
    vu0_q tmp[1];
    vu0_q off;
    vu0_q len;
    f32 r;
    f32 d;
    s32 near;
    vu0_q scaled;
    vu0_q factor;

    if (object->b20 == 0) {
        if (first_run(&object->bBE)) {
            func_L01_0042C160(object);
        }
        pos = object->q10;
        off = vu0_sub_xyz(pos, vars->q70);
        tmp[0] = vu0_sum_xy(vu0_mul(off, off));
        d = vu0_read_x(tmp[0]);
        r = vars->radius;
        near = d < r * r;
        if ((u8)near) {
            object->q10 = vu0_add_xyz(pos, vars->q0);
            func_L01_0042C3A0(object);
        } else {
            factor = vu0_float_x(r);
            object->q10 = vu0_add_xyz(vars->q70, vu0_scale_xyz(vars->q90, factor));
        }
        vars->wA8++;
        func_00449A28(&D_00222B9C, func_L01_0042C5B0, object);
        if (object->h6A > 0x4B) {
            func_0046C6B0(object);
            return;
        }
    }
    if (object->h6A < 0xFFFF) {
        object->h6A++;
    }
}
