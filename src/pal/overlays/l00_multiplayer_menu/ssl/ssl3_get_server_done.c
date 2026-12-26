/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct Type1 Type1;

extern s64 ssl3_get_message(Type1 *, s32, s32, s32, u64, s32 *);
extern s32 ssl3_send_alert(Type1 *, s32, s32);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);

// Reads the expected message and reports an unexpected nonempty body.
s32 ssl3_get_server_done(Type1 *arg0)
{
    s32 complete;
    s64 size = ssl3_get_message(arg0, 0x1160, 0x1161, 0xE, 0x1E, &complete);

    if (!complete) {
        return size;
    }
    if (size > 0) {
        ssl3_send_alert(arg0, 2, 0x32);
        ERR_put_error_pal(0x14, 0x91, 0x9F, NULL, 0);
    }
    return 1;
}
