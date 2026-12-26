#include "common.h"
#include "names/levels.h"

typedef struct { s32 a, b, c; } Msg12;

extern void func_L00_006EC318(void *, s32 *, s32);
extern void *moby_guber_event_new(void *, s32, s32, s32);

/* Sends a type 3 event carrying a copy of a 12-byte message. */
void flag_send_touch_event(void *target, Msg12 *message) {
    Msg12 msg = *message;
    func_L00_006EC318(moby_guber_event_new(target, 3, 0, 0xFA), (s32 *)&msg, 0xC);
}
