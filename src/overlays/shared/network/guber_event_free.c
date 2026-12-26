#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void guber_event_clear(void);
s32 guber_event_free_list = 0;

// Push the entry on the global linked list through its +0x58 link.
void guber_event_free(void *entry) {
    guber_event_clear();
    *(void **)((u8 *)entry + 0x58) = (void *)guber_event_free_list;
    guber_event_free_list = (s32)entry;
}
