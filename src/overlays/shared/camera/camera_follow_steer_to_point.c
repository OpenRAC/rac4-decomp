#include "actor_table.h"
#include "vu0.h"
#include "names/levels.h"

extern void camera_steer_toward_point(void *, vu0_q *, f32);

// Store the value and run the follow-up for the indexed actor.
void camera_follow_steer_to_point(s32 index, vu0_q *point, f32 value, f32 rate) {
    u8 *entry = ACTOR_ENTRY(index);
    u8 *object = ENTRY_OBJECT(entry);
    if (OBJECT_BUSY(object) == 0) {
        u8 *field = OBJECT_PARAMS(object);
        *(f32 *)(field + 0x1F4) = value;
        camera_steer_toward_point(object, point, rate);
    }
}
