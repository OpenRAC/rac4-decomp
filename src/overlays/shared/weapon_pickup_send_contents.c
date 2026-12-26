#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);
extern void func_L00_006EC318(void *, s32 *, s32);

// Call `moby_guber_event_new` and pass its result the two words at +0xC and +0x10 of
// the linked +0xAC object (4 bytes each) through func_L00_006EC318.
void weapon_pickup_send_contents(u8 *object) {
    s32 values[2];
    u8 *linked;
    void *sink;
    sink = moby_guber_event_new(object, 1, 0, 0xFA);
    linked = *(u8 **)(object + 0xAC);
    values[0] = *(s32 *)(linked + 0xC);
    func_L00_006EC318(sink, &values[0], 4);
    values[1] = *(s32 *)(linked + 0x10);
    func_L00_006EC318(sink, &values[1], 4);
}
