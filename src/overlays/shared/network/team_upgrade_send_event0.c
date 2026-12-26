#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, s32 *, s32);
extern void *moby_guber_event_new(s32, s32, s32, s32);

// Message writer: opens a stream with `moby_guber_event_new` (kind 0) and writes two
// words.
void team_upgrade_send_event0(s32 target, s32 value_a, s32 value_b) {
    s32 first;
    s32 second;
    void *stream = moby_guber_event_new(target, 0, 0, 0xFA);
    if (stream) {
        first = value_a;
        func_L00_006EC318(stream, &first, 4);
        second = value_b;
        func_L00_006EC318(stream, &second, 4);
    }
}
