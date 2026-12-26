/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

/* The point 0.4 behind the object, in world space. */
void homing_rocket_get_tail_position_level(Moby *moby, vu0_q *out) {
    vu0_q offset = vu0_pack(vu0_pair_const(0xBECCCCCD, 0), vu0_pair_const(0, 0x3F800000));

    *out = vu0_add_xyz(vu0_turn(offset, moby->matrix), moby->position);
}
