/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q rows[3];
} Obj;

/* The point at an offset (x, y, z) in an object's own axes from a position. */
vu0_q func_L01_0059EFC8(Obj *o, vu0_q position, f32 x, f32 y, f32 z) {
    vu0_q offset = vu0_turn(vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)), o->rows);
    return vu0_add_xyz(position, offset);
}
