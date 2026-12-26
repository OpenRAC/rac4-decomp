#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);
extern void func_006A9B38(void *, void *, s32);

/* Creates a network event of kind 7 and writes one byte to it. */
void capture_point_send_event7(s32 moby, s32 value) {
    s32 byte_value = value & 0xFF;
    void *event = moby_guber_event_new(moby, 7, 0, 250);
    if (event != 0) {
        u8 b = byte_value;
        func_006A9B38(event, &b, 1);
    }
}
