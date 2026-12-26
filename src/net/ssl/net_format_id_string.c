/* cflags: @ee296 -O2 -G0 */
#include "net_request.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char net_id_string_format[];
extern s32 libc_sprintf(char *, const char *, ...);
/* Writes a string and a number into the output buffer using a fixed format string, and returns
   0. */
s32 net_format_id_string(char *text, s32 value, s32 unused, char *buffer)
{
    libc_sprintf(buffer, net_id_string_format, text, value);
    return 0;
}
