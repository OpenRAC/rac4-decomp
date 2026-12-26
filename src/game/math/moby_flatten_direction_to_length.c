/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 pad0[48];
    vu0_q rows[3];
} Object;

extern vu0_q moby_inverse_rotate_vector(Object *object, vu0_q v, s32 local);

/* A direction scaled to a length on an object's own ground plane, turned by the object's matrix. */
vu0_q moby_flatten_direction_to_length(Object *object, vu0_q v, s32 local, f32 length) {
    v = moby_inverse_rotate_vector(object, v, local);
    v = vu0_resize_xy(&v, length);
    return vu0_turn(v, object->rows);
}
