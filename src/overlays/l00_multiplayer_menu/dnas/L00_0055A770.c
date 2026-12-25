/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_00532B38(void *, void *, void *, void *, void *, void *, void *, void *);

/* Encrypt blocks of eight bytes from input to output with context. Return
 * zero or an error on failure or short output. */
s32 func_L00_0055A770(s32 context, s32 input, s32 output, s32 blocks) {
    s32 produced;
    s32 bytes;
    s32 status;

    do {
        bytes = blocks * 8;
        status = func_L00_00532B38((void *)context, (void *)output, &produced, (void *)bytes, (void *)input, (void *)bytes, 0, 0);
        if (status != 0) {
            break;
        }
        if (produced != bytes) {
            status = -2;
        }
    } while (0);
    return status;
}
