/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q f0;
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

/* The point at +0x20 of the object's data, in world space. */
vu0_q func_0047AAE8(Moby *moby) {
    return vu0_add_xyz(vu0_turn(*(vu0_q *)(moby->vars + 0x20), moby->matrix), moby->position);
}
