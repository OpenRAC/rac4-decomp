/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern u8 D_003CD088[];

/* Stores the address D_003CD088 in *arg0 and returns 0.
 * Parameter arg0 receives the pointer. */
s32 func_00408050(void **out) {
    *out = D_003CD088;
    return 0;
}
