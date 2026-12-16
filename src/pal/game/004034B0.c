/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Copy the source including its terminator and return the original destination. */
char *func_004034B0(char *destination, const char *source)
{
    char *start = destination;

    while ((*destination++ = *source++) != '\0') {
    }
    return start;
}
