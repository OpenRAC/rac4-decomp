#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct GuberEvent GuberEvent;
struct GuberEvent {
    u32 header;
    s32 f4, owner_uid;
    char padC[0x49];
    u8 f55;
    char pad56[2];
    GuberEvent *next;
};
GuberEvent *guber_event_list_head = 0;

/* Find the first linked entry matching its owner, category, and optional flag. */
GuberEvent *guber_event_find(s32 *owner, s32 category, s32 flagged)
{
    GuberEvent *p = guber_event_list_head;
    s32 identifier = *owner;
    while (p) {
        if (p->owner_uid == identifier && (p->header & 15) == category && (!flagged || p->f55))
            break;
        p = p->next;
    }
    return p;
}
