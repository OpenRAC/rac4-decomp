#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);
extern void func_00611808(void *, void *, s32);

// Opens a message stream with `moby_guber_event_new` (kind 1) and writes one float word to it.
void capture_point_send_progress(void *target, f32 value) {
    f32 local;
    void *stream = moby_guber_event_new(target, 1, 0, 0);
    local = value;
    func_00611808(stream, &local, 4);
}
