#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s8 net_session_key_view[];
#define D_00169CE0 (D_00169CE0_[0])
extern s32 net_reply_1_05_user_data_short_view[];
#define D_1BC840 (D_1BC840_[0])
extern s32 net_reply_1_05_callback_short_view[];
#define D_1BCA38 (D_1BCA38_[0])

/* Clears a flag when the word at +0x18 is zero, then calls the optional handler with the 4th argument and a global; returns 0x1C. */
s32 net_on_reply_1_05(s32 arg0, s32 arg1, s32 arg2, s32 *reply) {
    s64 q = (s32)reply;
    if (reply[6] == 0) {
        net_session_key = 0;
    }
    if (net_reply_1_05_callback_short != 0) {
        ((s32 (*)(s64, s32))net_reply_1_05_callback_short)(q, net_reply_1_05_user_data_short);
    }
    return 0x1C;
}
