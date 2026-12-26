#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void objective_get_progress(void);
extern void objective_is_complete(void);
static void *hidden_moby_progress_interface[2] = {(void *)objective_get_progress, (void *)objective_is_complete};

/* For callback kind 20, writes 8 through out and returns the two-function table (progress and
   completion); returns 0 otherwise. */
s32 spawn_wave_get_interface(s32 unused, s32 kind, u32 *size) {
    if (kind == 20) {
        *size = 8;
        return (u32)hidden_moby_progress_interface;
    }
    return 0;
}
