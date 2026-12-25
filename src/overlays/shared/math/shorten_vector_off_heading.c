/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct {
    u8 pad0[0xB8];
    f32 angle;
} Obj;

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);

/* Keeps the division a division. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Scales a vector to between 70 and 100 percent of its length, shorter the more its heading
   differs from the angle at +0xB8 (up to 105 degrees). */
void shorten_vector_off_heading(Obj *obj, vu0_q *vector) {
    f32 angle_off = angle_distance(obj->angle, math_atan2(vec_x(*vector), vec_y(*vector)));
    f32 vector_length;

    angle_off = angle_off < 1.8325957f ? angle_off : 1.8325957f;
    vector_length = length(*vector);
    *vector = vu0_resize_copy(*vector, vector_length * (ratio(1.8325957f - angle_off, 1.8325957f) * 0.3f + 0.7f));
}
