#include "common.h"
#include "names/levels.h"

void *net_h_errno_ptr_mp();                              /* extern */

/* Calls `net_h_errno_ptr_mp`, the accessor for the host lookup error number. */
void *net_h_errno_ptr_forward(void) {
    return net_h_errno_ptr_mp();
}
