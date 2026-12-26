#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *rumble_patterns[];
extern s32 rumble_start(void *, void *);

/* Starts entry 'id' of the table at `rumble_patterns` (ids below 0x62) through `rumble_start`. Returns
   its result, or -1 for a bad id. */
s32 rumble_start_id(u32 id, void *ctx) {
    if (id < 0x62U) {
        return rumble_start(rumble_patterns[id], ctx);
    }
    return -1;
}
