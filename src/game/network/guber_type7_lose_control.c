#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 local_client_index[];
extern s32 guber_type7_accept_event(void *, s32, s32);
extern void guber_pool_release(void *);

/* Applies a release of control: when the event is accepted, records its sequence, runs the loss
   handler if this console held control, and clears the controller. */
void guber_type7_lose_control(void *guber, s32 sequence_in, s32 decider) {
    u8 *guber_bytes = guber;
    s32 sequence = sequence_in & 0xFF;
    if (guber_type7_accept_event(guber, sequence, decider & 0xFF) != 0) {
        *(u8 *)(guber_bytes + 0x50) = sequence;
        if (*(s32 *)(guber_bytes + 0x34) == local_client_index[0]) {
            guber_pool_release(guber);
        }
        *(s32 *)(guber_bytes + 0x34) = -1;
        *(s32 *)(guber_bytes + 4) = -1;
    }
}
