#include "common.h"
#include "names/levels.h"

void mp_screen_tick();                              /* extern */

/* Runs the shared menu update (`mp_screen_tick`) for the menu passed in. */
void func_L00_0071D100(void) {
    mp_screen_tick();
}
