/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Copy the string src to dst. Return dst. */
char *dnas_string_copy(char *dst, const char *src) {
    char *start = dst;

    while ((*dst++ = *src++) != 0) {
    }
    return start;
}
