#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Creates a record from the object's words and three flag bytes, then stores its derived word in the object. */
extern void *guber_event_create(int *arg0, int arg1, int arg2, int arg3);
extern void guber_event_write(u8 *arg0, s32 arg1, s32 arg2);

s32 guber_type7_channel = 0;

/* Sends a hand-over event to the deciding client's holder, carrying the guber's UID, the new
   controller, the sequence and the deciding client, and notes the event's time. */
void guber_type7_send_hand_over(s32 *guber, u8 client, u8 sequence, u8 decider) {
    u8 tmp[16];
    s32 uid;
    u32 *event;

    event = guber_event_create(guber_type7_channel, 3, 0, 0);
    event[20] = guber[18];
    uid = guber[0];
    guber_event_write(event, &uid, 4);
    tmp[0] = client;
    guber_event_write(event, tmp, 1);
    tmp[0] = sequence;
    guber_event_write(event, tmp, 1);
    tmp[0] = decider;
    guber_event_write(event, tmp, 1);
    guber[12] = event[1] + (event[0] >> 14);
}
