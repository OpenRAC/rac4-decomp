#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 guber_type7_accept_event(void *, s32, s32);
extern void guber_pool_acquire(void *, s32);
extern u8 online_session_state[];

/* Applies a grant of control: when the event is accepted, records its sequence and, if this
   console is not yet the controller, makes it so and calls the gain handler. */
void guber_type7_gain_control(void *guber, s32 sequence, s32 decider) {
    s32 value = sequence & 0xFF;

    if (guber_type7_accept_event(guber, value, decider & 0xFF) != 0) {
        u8 *net = online_session_state;

        *(u8 *)((u8 *)guber + 0x50) = value;
        if (*(s32 *)((u8 *)guber + 0x34) != *(s32 *)(net + 0x10)) {
            *(s32 *)((u8 *)guber + 0x34) = *(s32 *)(net + 0x10);
            *(s32 *)((u8 *)guber + 0x4) = *(s32 *)(net + 0x10);
            guber_pool_acquire(guber, 0);
        }
    }
}
