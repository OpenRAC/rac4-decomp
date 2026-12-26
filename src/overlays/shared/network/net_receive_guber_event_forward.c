#include "common.h"
#include "names/levels.h"

void net_receive_guber_event();                              /* extern */

/* Calls `net_receive_guber_event` with the arguments passed in. */
void net_receive_guber_event_forward(void) {
    net_receive_guber_event();
}
