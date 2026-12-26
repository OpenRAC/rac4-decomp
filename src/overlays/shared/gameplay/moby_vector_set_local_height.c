/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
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

extern vu0_q moby_inverse_rotate_vector(void *, vu0_q, const vu0_q *);

/* v in the axes of basis, its height replaced, turned back by the object's matrix. */
vu0_q moby_vector_set_local_height(Moby *moby, vu0_q v, const vu0_q *basis, f32 z) {
    v = moby_inverse_rotate_vector(moby, v, basis);
    v = vu0_set_z(v, vu0_float_x(z));
    return vu0_turn(v, moby->matrix);
}
