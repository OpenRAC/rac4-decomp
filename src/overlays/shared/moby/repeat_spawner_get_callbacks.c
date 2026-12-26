#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void repeat_spawner_start(void);
extern void repeat_spawner_is_running(void);
void *repeat_spawner_callbacks[2] = {(void *)repeat_spawner_start, (void *)repeat_spawner_is_running};

/* Class query: for selector 11 writes 16 to the out word and returns the table of the two
   callbacks of this class; returns 0 for any other selector. */
s32 repeat_spawner_get_callbacks(s32 unused, s32 selector, u32 *out) {
    if (selector == 11) {
        *out = 16;
        return (u32)repeat_spawner_callbacks;
    }
    return 0;
}
