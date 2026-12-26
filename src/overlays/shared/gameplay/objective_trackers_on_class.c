#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void objective_tracker_count_class(void *, void *);
extern s32 moby_active_list_head;

// Walk the list from `moby_active_list_head` (next pointer at +0x28) and run `objective_tracker_count_class`
// on every item of type 0x2682.
void objective_trackers_on_class(void *param) {
    void *item = (void *)moby_active_list_head;
    while (item) {
        if (*(s16 *)(item + 0xBC) == 0x2682) objective_tracker_count_class(item, param);
        item = *(void **)(item + 0x28);
    }
}
