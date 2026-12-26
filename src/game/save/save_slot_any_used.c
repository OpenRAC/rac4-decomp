#include "common.h"
#include "names/game.h"

extern s32 save_slot_is_used(s32 arg0);

// Loop through indices 0-3, return 1 if `save_slot_is_used` returns nonzero for any, else 0.
s32 save_slot_any_used(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (save_slot_is_used(i) != 0) {
            return 1;
        }
    }
    return 0;
}
