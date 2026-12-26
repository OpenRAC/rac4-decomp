#include "common.h"
#include "names/core.h"

void interrupt_signal_sema();                                  /* extern */

/* Callback that signals a semaphore with interrupts disabled, passing its argument through to
   `interrupt_signal_sema`. */
void net_power_off_callback(void) {
    interrupt_signal_sema();
}
