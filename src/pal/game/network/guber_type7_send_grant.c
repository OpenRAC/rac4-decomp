#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern void guber_event_write(void *, void *, s32);
s32 guber_type7_channel = 0;
extern u32 *guber_event_create(s32, s32, s32, s32);

/* Sends a grant of control to a client on the type-7 channel, carrying the guber's UID, the
   sequence and the deciding client, and notes the event's time in the guber. From rac3-decomp's func_L39_0066DA90. */
void guber_type7_send_grant(s32 *guber, s32 client, u8 sequence, u8 decider) {
    u8 b[2];
    s32 uid;
    u32 *event;
    event = guber_event_create(guber_type7_channel, 1, 0, 0);
    event[20] = client;
    uid = *guber;
    guber_event_write(event, &uid, 4);
    b[0] = sequence;
    guber_event_write(event, b, 1);
    b[0] = decider;
    guber_event_write(event, b, 1);
    guber[12] = event[1] + (event[0] >> 14);
}
