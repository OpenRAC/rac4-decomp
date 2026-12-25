/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "pal/network_time.h"
#include "names/pal/net.h"

/* Read YYMMDDhhmmss and count seconds from noon. */
s32 cert_parse_utc_time(TimeValue *value, const char *text, s32 result)
{
#include "pal/network_time.inc"
}
