#include "common.h"
#include "names/levels.h"

void *moby_guber_event_new(void *, s32, s32, s32);

// Open a stream with `moby_guber_event_new` (kind 2, 0xFA) and discard it.
void weapon_pickup_send_expire(void *object) {
    moby_guber_event_new(object, 2, 0, 0xFA);
}
