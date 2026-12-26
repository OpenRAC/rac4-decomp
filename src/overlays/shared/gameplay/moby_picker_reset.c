#include "common.h"
#include "names/levels.h"

// Reset pvar+0x80 and +0x88 to 0 and pvar+0x86 to -1.

typedef struct MobyPickerVars {
    char _p0[0x80];
    s32 callbacks;
    char _p84[0x86 - 0x84];
    s16 selected;
    s16 last_result;
} MobyPickerVars;

typedef struct Moby {
    char _p0[0xAC];
    MobyPickerVars *pvars;
} Moby;

/* Forgets the chosen slot: sets the selected index to -1 and clears the callback table and last
   result. */
void moby_picker_reset(Moby *moby) {
    MobyPickerVars *vars = moby->pvars;

    vars->selected = -1;
    vars->last_result = 0;
    vars->callbacks = 0;
}
