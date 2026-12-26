/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Copy the source including its terminator and return the original destination. */
char *dnas_string_copy(char *destination, const char *source)
{
    char *start = destination;

    while ((*destination++ = *source++) != '\0') {
    }
    return start;
}
