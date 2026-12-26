#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, int *, int);
extern void *moby_guber_event_new(void *, int, int, int);

// Message writer: opens a stream with `moby_guber_event_new` (kind 1) and writes a
// word and two bytes through func_L00_006EC318.
void mp_match_send_command_choice(void *target, int value, int byte_a, int byte_b) {
    struct { char byte; char pad[15]; int value; } temp;
    void *stream = moby_guber_event_new(target, 1, 0, 0xFA);
    if (stream != 0) {
        temp.value = value;
        func_L00_006EC318(stream, &temp.value, 4);
        temp.byte = byte_a;
        func_L00_006EC318(stream, (int *)&temp.byte, 1);
        temp.byte = byte_b;
        func_L00_006EC318(stream, (int *)&temp.byte, 1);
    }
}
