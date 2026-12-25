#include "common.h"
#include "names/levels.h"

void *moby_guber_event_new(void *, s32, s32, s32);

// Open a stream with `moby_guber_event_new` (kind 1, 0xFA) and discard it.
void func_L41_003D4E88(void *object) {
    moby_guber_event_new(object, 1, 0, 0xFA);
}
