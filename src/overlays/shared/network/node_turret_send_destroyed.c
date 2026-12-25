#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);
extern u8 *moby_guber_event_find(void *, s32, s32);
extern void guber_event_remove(u8 *);

/* Sends a new guber event for the object, and removes the earlier one of kind 2 when its byte at
   +0x55 is set. */
void node_turret_send_destroyed(void *moby) {
    u8 *event;
    moby_guber_event_new(moby, 1, 0, 0xFA);
    event = moby_guber_event_find(moby, 2, 0);
    if (event != NULL && event[0x55] != 0) {
        guber_event_remove(event);
    }
}
