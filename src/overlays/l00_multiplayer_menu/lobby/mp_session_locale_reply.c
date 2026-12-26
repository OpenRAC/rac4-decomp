/* cflags: -Wuninitialized */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

/* Reply callback for the locale request: records menu error 92 on a nonzero status and clears
   the wait flag. */
s32 mp_session_locale_reply(void *reply)
{
    u8 *lobby = mp_session;
    s32 status = *(s32 *)((u8 *)reply + 0x18);
    u8 *session = *(u8 **)(lobby + 0x64);
    if (*(s32 *)((u8 *)reply + 0x18)) {
        status = *(s32 *)(lobby + 0x14);
        *(s32 *)(lobby + 0x10) = 92;
        if (!status)
            *(s32 *)(lobby + 0x14) = 92;
    }
    session[0x174] = 0;
    return status;
}
