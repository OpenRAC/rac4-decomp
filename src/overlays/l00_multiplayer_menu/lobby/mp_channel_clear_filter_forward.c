#include "common.h"
#include "names/levels.h"

void mp_channel_clear_filter();                              /* extern */

/* Calls `mp_channel_clear_filter` with the caller's arguments unchanged. */
void mp_channel_clear_filter_forward(void) {
    mp_channel_clear_filter();
}
