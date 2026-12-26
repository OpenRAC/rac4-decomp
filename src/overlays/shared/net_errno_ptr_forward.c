#include "common.h"
#include "names/levels.h"

void net_errno_ptr_mp();                              /* extern */

/* Calls `net_errno_ptr_mp`, the accessor for the network error number. */
void net_errno_ptr_forward(void) {
    net_errno_ptr_mp();
}
