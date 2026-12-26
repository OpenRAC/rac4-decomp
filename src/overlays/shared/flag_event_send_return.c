#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, void *, s32);
extern void *moby_guber_event_new(s32, s32, s32, s32);

// Message writer: opens a stream with `moby_guber_event_new` (kind 1) and writes two
// bytes. Unlike its siblings it does not check that the stream was opened.
void flag_event_send_return(s32 target, s32 byte_a, u8 byte_b) {
    s8 value;
    void *stream = moby_guber_event_new(target, 1, 0, 0);
    value = byte_a;
    func_L00_006EC318(stream, &value, 1);
    value = byte_b;
    func_L00_006EC318(stream, &value, 1);
}
