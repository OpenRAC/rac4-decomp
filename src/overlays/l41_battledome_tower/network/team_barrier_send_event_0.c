#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);

/* Creates a network event of kind 0 for the moby. */
void team_barrier_send_event_0(void *moby) {
    moby_guber_event_new(moby, 0, 0, 0xFA);
}
