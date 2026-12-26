/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x20];
    vu0_q rows[4];
    u8 pad60[0x40];
    vu0_q position;
} Object;

/* A point at a distance and an angle around the z axis. */
static __inline__ vu0_q around(f32 distance, f32 angle) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_pack(vu0_pair_floats(pair[1] * distance, pair[0] * distance), vu0_pair_const(0, 0));
}

/* Sets x, y and z of a point to a place around the z axis, at height 0. */
static __inline__ void set_around(vu0_q *point, f32 distance, f32 angle) {
    *point = vu0_set_xyz(*point, around(distance, angle));
}

/* A vector turned by four rows. */
static __inline__ void turn(vu0_q *v, const vu0_q *rows) {
    vu0_q turned[1];

    turned[0] = vu0_turn4(*v, rows);
    *v = turned[0];
}

/* Places a point around an object: at a distance and an angle from its axis and at a height, in the object's own directions;
   its position is added when asked for. */
void object_offset_point_polar(Object *object, vu0_q *point, f32 distance, f32 angle, f32 height, s32 place) {
    set_around(point, distance, angle);
    *point = vu0_set_z(*point, vu0_float_x(height));
    turn(point, object->rows);
    if (place != 0) {
        *point = vu0_add_xyz(*point, object->position);
    }
}
