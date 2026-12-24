/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern u8 D_004A3510[];

/* Stores the address D_004A3510 in *arg0 and returns 0.
 * Parameter arg0 receives the pointer. */
s32 func_L00_00543E78(void **out) {
    *out = D_004A3510;
    return 0;
}
