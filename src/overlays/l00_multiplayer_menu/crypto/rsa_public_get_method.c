/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern u8 D_004A3510[];

/* Stores the address D_004A3510 in *arg0 and returns 0.
 * Parameter arg0 receives the pointer. */
s32 rsa_public_get_method(void **out) {
    *out = D_004A3510;
    return 0;
}
