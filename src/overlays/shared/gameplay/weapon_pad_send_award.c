#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, s32 *, s32);
extern void *moby_guber_event_new(void *, s32, s32, s32);

// Message writer: opens a stream with `moby_guber_event_new` (kind 0) and writes two words.
void weapon_pad_send_award(void *target, int value_a, int value_b) {
    int first;
    int second;
    void *stream = moby_guber_event_new(target, 0, 0, 0);
    if (stream != 0) {
        first = value_a;
        func_L00_006EC318(stream, &first, 4);
        second = value_b;
        func_L00_006EC318(stream, &second, 4);
    }
}
