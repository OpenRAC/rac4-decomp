#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 libc_sscanf(void *, const char *, ...);
extern s32 net_file_tag_format[];

/* Parses a tag string into a record index and a serial number. */
void net_file_parse_tag(s32 tag, s32 index_out, s32 serial_out) {
    libc_sscanf((void *)tag, (const char *)net_file_tag_format, (u32 *)index_out, (u32 *)serial_out);
}
