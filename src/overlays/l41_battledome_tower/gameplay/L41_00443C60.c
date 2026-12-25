#include "common.h"
#include "names/levels.h"

extern void func_00611808(void *, s32 *, s32);
extern void *moby_guber_event_new(s32, s32, s32, s32);

// Message writer: opens a stream with `moby_guber_event_new` (kind 3) and writes two
// words.
void func_L41_00443C60(s32 target, s32 value_a, s32 value_b) {
    s32 first;
    s32 second;
    void *stream = moby_guber_event_new(target, 3, 0, 0xFA);
    if (stream) {
        first = value_a;
        func_00611808(stream, &first, 4);
        second = value_b;
        func_00611808(stream, &second, 4);
    }
}
