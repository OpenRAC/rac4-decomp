/* cflags: -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 libc_sscanf(void *, const char *, ...);
extern const char net_file_tag_format[];

/* Parses a tag string into a record index and a serial number. */
s32 net_file_parse_tag(void *a0, s32 a1, s32 a2)
{
    return libc_sscanf(a0, net_file_tag_format, a1, a2);
}
