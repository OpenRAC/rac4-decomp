/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q rows[3];
} Path;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Path *path;
} Follower;

/* One lane of a vector, picked by its number. */
static __inline__ f32 lane_float(vu0_q v, s32 lane) {
    vu0_q saved[1];

    v = vu0_turn_to(v, lane * 4);
    saved[0] = v;
    return vu0_first_lane(v);
}

/* Moves the last three places of a path one on and puts the present place in front; the fourth lanes stay where they are. */
void falling_missile_shift_trail(Follower *follower) {
    Path *path = follower->path;
    f32 first = lane_float(path->rows[0], 3);
    f32 second = lane_float(path->rows[1], 3);
    f32 third = lane_float(path->rows[2], 3);

    path->rows[2] = path->rows[1];
    path->rows[1] = path->rows[0];
    path->rows[0] = follower->pos;
    path->rows[2] = vu0_set_w(path->rows[2], vu0_w_float(third));
    path->rows[1] = vu0_set_w(path->rows[1], vu0_w_float(second));
    path->rows[0] = vu0_set_w(path->rows[0], vu0_w_float(first));
}
