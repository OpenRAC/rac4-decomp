#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, int, int, int);
extern void func_006A9B38(void *, void *, int);

// Write the given 32-bit value into the object through a sink made from it.
void weapon_pickup_send_taken(void *object, int value) {
    void *sink = moby_guber_event_new(object, 0, 0, 0xFA);
    int local = value;
    func_006A9B38(sink, &local, 4);
}
