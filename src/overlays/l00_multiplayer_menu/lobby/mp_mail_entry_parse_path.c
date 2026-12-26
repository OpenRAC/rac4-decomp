#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sscanf(void *p, const char *fmt, ...);
extern u8 str_msgs_u_s_msg[];

/* parses a message and records it in the menu state */
s32 mp_mail_entry_parse_path(s32 *arg0, u8 *arg1) {
    s32 temp;

    if ((libc_sscanf(arg1, str_msgs_u_s_msg, arg0 + 1, arg0 + 2, arg0 + 3) ^ 3) == 0) {
        temp = *(s32 *)(arg1 + 0x98);
        arg0[0] = 3;
        arg0[4] = temp;
    }
    return 0;
}
