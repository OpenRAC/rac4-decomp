#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, int *, int);
extern void *moby_guber_event_new(void *, int, int, int);

// Message writer: opens a stream with `moby_guber_event_new` (kind 1) and writes
// three words.
void weapon_pad_send_setup(void *target, int value_a, int value_b, int value_c) {
    int first, second, third;
    void *stream = moby_guber_event_new(target, 1, 0, 0xFA);
    if (stream != 0) {
        first = value_a;
        func_L00_006EC318(stream, &first, 4);
        second = value_b;
        func_L00_006EC318(stream, &second, 4);
        third = value_c;
        func_L00_006EC318(stream, &third, 4);
    }
}
