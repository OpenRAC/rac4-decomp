/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 pad0[48];
    vu0_q rows[3];
} Object;

extern vu0_q func_0047AA40(Object *object, vu0_q v, s32 local);

/* A direction scaled to a length on an object's own ground plane, turned by the object's matrix. */
vu0_q func_0047AB30(Object *object, vu0_q v, s32 local, f32 length) {
    v = func_0047AA40(object, v, local);
    v = vu0_resize_xy(&v, length);
    return vu0_turn(v, object->rows);
}
