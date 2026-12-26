#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* Landing note: `guber_type7_channel` is defined in src/pal/game/network/guber_type7_spawn_event.c; this function belongs in that file. */
s32 guber_type7_channel = 0;
extern void *guber_event_create(s32, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);

/* Sends a release of control to the current controller, carrying the guber's UID, the sequence
   and the deciding client. From rac3-decomp's func_L39_0066DC28. */
void guber_type7_send_release(s32 *a0, u8 a1, u8 a2) {
    u8 byte[16];
    s32 word[4];
    void *context;

    context = guber_event_create(guber_type7_channel, 2, 0, 0);
    *(s32 *)((u8 *)context + 0x50) = a0[18];
    word[0] = a0[0];
    guber_event_write(context, word, 4);
    byte[0] = a1;
    guber_event_write(context, byte, 1);
    byte[0] = a2;
    guber_event_write(context, byte, 1);
}
