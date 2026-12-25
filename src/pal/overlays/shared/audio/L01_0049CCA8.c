/* cflags: @ee296 -O2 -G8 */
#include "pal/tracked_moby.h"
#include "names/pal/level_01.h"

/* Adds one to the active announcer's counter at pvar+8, which its comments use as time since the
   last remark (probably). Forgets the pointer if it is no longer a class 0x26C2 moby. */
void func_L01_0049CCA8(void)
{
    PalTrackedMoby *moby = announcer_moby;
    PalTrackedMobyVars *variables;

    if (moby == NULL) {
        return;
    }
    if (moby->oclass != 0x26C2) {
        announcer_moby = NULL;
        return;
    }

    variables = moby->variables;
    if (variables != NULL) {
        variables->count++;
    }
}
