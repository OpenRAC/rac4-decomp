#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, int, int, int);
extern void func_00611808(void *, void *, int);

// Write the given 32-bit value into the object through a sink made from it.
void turret_event_send_target(void *object, int value) {
    void *sink = moby_guber_event_new(object, 0, 0, 0xFA);
    int local = value;
    func_00611808(sink, &local, 4);
}
