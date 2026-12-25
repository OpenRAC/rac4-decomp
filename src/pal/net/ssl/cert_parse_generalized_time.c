/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "pal/network_time.h"
#include "names/pal/net.h"

/* Reads a time written with a four-digit year into a day and seconds count. */
s32 cert_parse_generalized_time(TimeValue *value, const char *text, s32 result)
{
#include "pal/network_time.inc"
}
