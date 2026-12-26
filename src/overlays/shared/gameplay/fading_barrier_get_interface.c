#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void fading_barrier_turn_on(void);
extern void fading_barrier_turn_off(void);
static void *fading_barrier_switch_interface[2] = {(void *)fading_barrier_turn_on, (void *)fading_barrier_turn_off};

/* For selector 19, stores 12 through out and returns a table of the two functions that turn the
   barrier on and off; otherwise returns 0. */
s32 fading_barrier_get_interface(s32 unused, s32 selector, u32 *out) {
    if (selector == 19) {
        *out = 12;
        return (u32)fading_barrier_switch_interface;
    }
    return 0;
}
