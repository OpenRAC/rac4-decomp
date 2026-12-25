/* cflags: -G0 */
#include "common.h"
#include "names/pal/core.h"

extern s32 (*D_00212200)();

#include "pal/profile_001721E0.h"

/* Copy the word at 0x218 into the table slot selected by the byte at 0x6C9 + the
   third argument, then let the installed hook adjust the result. */
s32 net_on_message_14(s32 a0, s32 a1, s32 sender, s32 a3)
{
    u8 c = D_001721E0.f6C9[sender];
    s32 r;

    if (c < 10) {
        D_001721E0.f6A0[c] = D_001721E0.region20.words.f218;
    }
    r = -1;
    if (D_00212200 != 0) {
        r = D_00212200(a0, a1, sender, a3);
    }
    return r;
}
