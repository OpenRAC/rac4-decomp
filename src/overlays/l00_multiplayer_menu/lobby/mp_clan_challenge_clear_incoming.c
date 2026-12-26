#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_clan_challenge_message_types[];
extern void mp_message_queue_remove(s32, s32);

s8 mp_clan_incoming_challenge_prompted = 0;

/* Clears a flag byte and calls `mp_message_queue_remove` with a global value and -1 */
void mp_clan_challenge_clear_incoming(void) {
    mp_message_queue_remove(mp_clan_challenge_message_types[0], -1);
    mp_clan_incoming_challenge_prompted = 0;
}
