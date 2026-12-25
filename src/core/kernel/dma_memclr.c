/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac2-decomp func_00126F00 (commit 1243c8ea) */
#include "common.h"
#include "names/core.h"

/* Zeroes n bytes. */
void dma_memclr(char *dst, int n) {
    while (n-- != 0) {
        *dst++ = 0;
    }
}
