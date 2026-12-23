/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Copy the string src to dst. Return dst. */
char *func_L00_005334A0(char *dst, const char *src) {
    char *start = dst;

    while ((*dst++ = *src++) != 0) {
    }
    return start;
}
