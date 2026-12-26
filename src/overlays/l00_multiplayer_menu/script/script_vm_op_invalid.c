/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Return 2. A table of function pointers holds this function several times. */
s32 script_vm_op_invalid(void) {
    return 2;
}
