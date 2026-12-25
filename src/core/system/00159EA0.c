#include "common.h"

void func_00126BD0();                                  /* extern */

/* Callback that signals a semaphore with interrupts disabled, passing its argument through to
   func_00126BD0. */
void func_00159EA0(void) {
    func_00126BD0();
}
