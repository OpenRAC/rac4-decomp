/* cflags: @ee296 -O2 -G8 */
#include "pal/tracked_moby.h"

void func_L01_0049CCA8(void)
{
    PalTrackedMoby *moby = D_00221D70;
    PalTrackedMobyVars *variables;

    if (moby == NULL) {
        return;
    }
    if (moby->oclass != 0x26C2) {
        D_00221D70 = NULL;
        return;
    }

    variables = moby->variables;
    if (variables != NULL) {
        variables->count++;
    }
}
