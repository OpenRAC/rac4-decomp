#include "common.h"
#include "names/levels.h"
extern s32 moby_guber_event_new(void *, s32, s32, s32);
extern void func_L00_006EC318(s32, void *, s32);
/* Creates a network event of the given type on a moby and writes the type, a 16-byte block
   (probably a vector), a float and two integers into it. */
void prompt_pad_send_event(void *object, s32 event_type, void *data, s32 arg3, s32 arg4, f32 value) {
    s32 sent_type;
    f32 sent_value;
    s32 sent_arg3;
    s32 sent_arg4;
    s32 event = moby_guber_event_new(object, event_type, 0, -1);
    sent_type = event_type;
    func_L00_006EC318(event, &sent_type, 4);
    func_L00_006EC318(event, data, 16);
    sent_value = value;
    func_L00_006EC318(event, &sent_value, 4);
    sent_arg3 = arg3;
    func_L00_006EC318(event, &sent_arg3, 4);
    sent_arg4 = arg4;
    func_L00_006EC318(event, &sent_arg4, 4);
}
