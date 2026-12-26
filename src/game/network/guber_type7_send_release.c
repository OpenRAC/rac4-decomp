#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *guber_event_create(s32, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);

s32 guber_type7_channel = 0;

/* Sends a release of control to the current controller, carrying the guber's UID, the sequence
   and the deciding client. From rac3-decomp's func_L39_0066DC28. */
void guber_type7_send_release(s32 *guber, u8 sequence, u8 decider) {
    u8 tmp[16];
    s32 uid[4];
    s32 event = (s32)guber_event_create(guber_type7_channel, 2, 0, 0);
    *(s32 *)(event + 80) = guber[18];
    uid[0] = guber[0];
    guber_event_write((void *)event, uid, 4);
    tmp[0] = sequence;
    guber_event_write((void *)event, tmp, 1);
    tmp[0] = decider;
    guber_event_write((void *)event, tmp, 1);
}
