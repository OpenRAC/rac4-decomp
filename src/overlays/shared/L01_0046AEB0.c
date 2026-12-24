/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Obj {
    u8 pad0[0xC0];
    vu0_q fC0[3];
} Obj;

/* Turns the object's three axes by a quaternion. */
void func_L01_0046AEB0(Obj *o, vu0_q q) {
    vu0_q *m = o->fC0;

    o->fC0[0] = vu0_spin(m[0], vu0_scale(q, vu0_root2_x()));
    o->fC0[1] = vu0_spin(m[1], vu0_scale(q, vu0_root2_x()));
    o->fC0[2] = vu0_spin(m[2], vu0_scale(q, vu0_root2_x()));
}
