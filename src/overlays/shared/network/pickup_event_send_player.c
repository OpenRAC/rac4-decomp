#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);
extern void func_00611808(void *, void *, s32);

/* Sends a type 1 event on the pickup carrying one word, the id of the player who took it. */
void pickup_event_send_player(void *pickup, s32 player_uid) {
    void *event = moby_guber_event_new(pickup, 1, 0, 0xFA);
    s32 sent_uid = player_uid;
    func_00611808(event, &sent_uid, 4);
}
