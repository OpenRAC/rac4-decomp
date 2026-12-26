#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 str_msgs_u_s_msg[];
extern void libc_sprintf(u8 *, u8 *, s32, s32, s32);

/* Formats the entry's file name from its three key numbers into path. */
void mp_mail_entry_format_path(s32 *entry, u8 *path) {
    libc_sprintf(path, str_msgs_u_s_msg, entry[1], entry[2], entry[3]);
}
