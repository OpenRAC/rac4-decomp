#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void encounter_moby_get_progress(void);
extern void encounter_moby_is_finished(void);
void *encounter_moby_interface[2] = {(void *)encounter_moby_get_progress, (void *)encounter_moby_is_finished};

/* For selector 20, writes 8 to the output and returns the address of a two-function table;
   otherwise returns zero. */
s32 encounter_moby_get_interface(s32 unused, s32 selector, u32 *out) {
    if (selector == 20) {
        *out = 8;
        return (u32)encounter_moby_interface;
    }
    return 0;
}
