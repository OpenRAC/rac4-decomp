#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, s32, s32, s32);
extern void func_00611808(void *, void *, s32);

/* Sends the item stand's type 1 event, carrying the id of the player who took the item. */
void item_stand_send_taken(void *moby, s32 player_id) {
    void *event = moby_guber_event_new(moby, 1, 0, 0xFA);
    s32 payload = player_id;
    func_00611808(event, &payload, 4);
}
