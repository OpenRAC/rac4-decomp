#include "common.h"
#include "names/levels.h"
extern s32 moby_guber_event_new(void *, s32, s32, s32);
extern void func_L00_006EC318(s32, void *, s32);
/* Sends a type 0 event on the object carrying a float and two integers. */
void tower_balance_send_event(void *object, s32 arg1, s32 arg2, f32 value) {
    f32 sent_value;
    s32 sent_arg1;
    s32 sent_arg2;
    s32 event = moby_guber_event_new(object, 0, 0, 0);
    sent_value = value;
    func_L00_006EC318(event, &sent_value, 4);
    sent_arg1 = arg1;
    func_L00_006EC318(event, &sent_arg1, 4);
    sent_arg2 = arg2;
    func_L00_006EC318(event, &sent_arg2, 4);
}
