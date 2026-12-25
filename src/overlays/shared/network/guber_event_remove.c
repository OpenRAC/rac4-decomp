#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

u8 *guber_event_list = 0;
extern void func_L00_006EC290(void *entry);

/* Unlinks the event from the event list and frees it. */
void guber_event_remove(u8 *event) {
    u8 *cursor;
    u8 *prev = 0;
    for (cursor = guber_event_list; cursor != 0; cursor = *(u8 **)(cursor + 0x58)) {
        if (cursor == event) {
            if (prev == 0) {
                guber_event_list = *(u8 **)(event + 0x58);
            } else {
                *(u8 **)(prev + 0x58) = *(u8 **)(event + 0x58);
            }
            *(u8 **)(event + 0x58) = 0;
            func_L00_006EC290(event);
            break;
        }
        prev = cursor;
    }
}
