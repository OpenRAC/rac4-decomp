#include "actor_table.h"
#include "names/levels.h"

extern void camera_steer_stick_to_direction(void *, f32);

// Store a nonzero value and run the follow-up for the indexed actor.
void camera_follow_steer_to_direction(s32 index, f32 value, f32 rate) {
    u8 *entry = ACTOR_ENTRY(index);
    u8 *object = ENTRY_OBJECT(entry);
    if (OBJECT_BUSY(object) == 0 && value != 0.0f) {
        u8 *field = OBJECT_PARAMS(object);
        *(f32 *)(field + 0x1F4) = value;
        camera_steer_stick_to_direction(object, rate);
    }
}
