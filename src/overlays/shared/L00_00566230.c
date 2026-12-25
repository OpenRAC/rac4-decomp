#include "common.h"
#include "names/levels.h"

void net_errno_ptr_mp();                              /* extern */

/* Calls `net_errno_ptr_mp`, the accessor for the network error number. */
void func_L00_00566230(void) {
    net_errno_ptr_mp();
}
