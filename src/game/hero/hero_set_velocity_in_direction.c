/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x130];
    vu0_q velocity;
    u8 pad140[0x1644];
    f32 speed;
} Mover;

/* Stores a vector resized to a length as the object's velocity. */
static __inline__ void set_velocity(Mover *mover, const vu0_q *v, f32 length) {
    mover->velocity = vu0_resize_at(v, length);
}

/* Gives the object a velocity along a direction, at its own speed. */
void hero_set_velocity_in_direction(Mover *mover, const vu0_q *direction) {
    set_velocity(mover, direction, mover->speed);
}
