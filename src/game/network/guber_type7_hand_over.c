#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

void guber_pool_release(void);
void guber_type7_send_grant(void *, s32, s32, s32);
extern s32 local_client_index[];

/* Hands control to another client: runs the loss handler if this console held it, sends the
   grant and clears the controller. */
void guber_type7_hand_over(void *guber, s32 client, s32 sequence, s32 decider) {
    s32 arg2_masked, arg3_masked;

    arg2_masked = sequence & 0xFF;
    arg3_masked = decider & 0xFF;

    if (*(s32 *)((u8 *)guber + 0x34) == local_client_index[0]) {
        guber_pool_release();
    }

    guber_type7_send_grant(guber, client, arg2_masked, arg3_masked);

    *(s32 *)((u8 *)guber + 0x34) = -1;
    *(s32 *)((u8 *)guber + 0x4) = -1;
}
