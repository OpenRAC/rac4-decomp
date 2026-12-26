#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void guber_event_deliver(u8 *entry);
extern s32 guber_local_creator_id;
extern u8 online_session_state_short[];
u8 *guber_event_active_list = 0;
u8 *guber_event_retired_list = 0;

// Move the entries that have not ended onto the deferred list, then release the marked deferred entries.
void guber_events_deliver_pending(void) {
    u8 *prev;
    u8 *p;
    u8 *next;
    u8 *g;

    prev = 0;
    p = guber_event_active_list;
    if (p != 0) {
        g = online_session_state_short;
        do {
            if (p[0x55] == 0 && !(*(s32 *)(g + 0x218) < *(s32 *)(p + 4) + (s32)(*(u32 *)p >> 14))) {
                next = *(u8 **)(p + 0x58);
                if (prev == 0) {
                    guber_event_active_list = next;
                } else {
                    *(u8 **)(prev + 0x58) = next;
                }
                *(u8 **)(p + 0x58) = guber_event_retired_list;
                guber_event_retired_list = p;
                p = next;
            } else {
                prev = p;
                p = *(u8 **)(p + 0x58);
            }
        } while (p != 0);
    }
    p = guber_event_retired_list;
    while (p != 0) {
        if (*(s32 *)(p + 0x50) == -1 || *(s32 *)(p + 0x50) == guber_local_creator_id) {
            guber_event_deliver(p);
        }
        p = *(u8 **)(p + 0x58);
    }
}
