#include "common.h"
#include "names/levels.h"

extern void func_L00_006EC318(void *, s32 *, s32);
extern s32 moby_guber_event_new(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Creates a network event of kind 8 and writes a byte and then a word to it. */
void capture_point_send_event8(s32 moby, s32 byte_arg, s32 word_value) {
    s32 byte_value = byte_arg & 0xFF;
    s32 event = moby_guber_event_new(moby, 8, 0, 250);
    if (event != 0) {
        u8 b[16];
        s32 w;
        b[0] = byte_value;
        func_L00_006EC318((void *)event, (s32 *)b, 1);
        w = word_value;
        func_L00_006EC318((void *)event, &w, 4);
    }
}
