/* cflags: -G0 */
#include "common.h"
#include "names/net.h"

/* Returns the input pointer and length unchanged through two outputs. */
void http_connection_encrypt(s32 a0, s32 a1, s32 a2, s32 *a3, s32 *t0) {
    *t0 = a2;
    *a3 = a1;
}
