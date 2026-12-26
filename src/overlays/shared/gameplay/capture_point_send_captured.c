#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, s32 *, s32);
extern void *moby_guber_event_new(s32, s32, s32, s32);

// Message writer: opens a stream with `moby_guber_event_new` (kind 2) and writes two
// words, without checking that the stream was opened.
void capture_point_send_captured(s32 target, s32 value_a, s32 value_b) {
    s32 first;
    s32 second;
    void *stream = moby_guber_event_new(target, 2, 0, 0);
    first = value_a;
    func_L00_006EC318(stream, &first, 4);
    second = value_b;
    func_L00_006EC318(stream, &second, 4);
}
