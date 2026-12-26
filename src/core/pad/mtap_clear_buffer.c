#include "common.h"
#include "names/core.h"

void mtap_set_buffer();                                 /* extern */

/* Sends multitap request 6 with the argument 0. */
void mtap_clear_buffer(void) {
    mtap_set_buffer(0);
}
