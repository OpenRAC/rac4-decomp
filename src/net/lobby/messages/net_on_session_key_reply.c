/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "net_request.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SessionKeyReply SessionKeyReply;
struct SessionKeyReply {
    char _p0[0x18];
    s32 status;
};

s32 libc_strncpy(void *, void *, s32);
extern s32 net_reply_4_27_user_data[];
extern s32 (*net_reply_4_27_callback)(void *, s32);

/* Reply handler: when the status word at +0x18 is 0, saves the 17-byte session key at +0x1C of
   the reply; then calls the registered callback. Returns 48, probably the size of the reply. */
s32 net_on_session_key_reply(s32 arg0, s32 arg1, s32 arg2, SessionKeyReply *reply) {
    if (reply->status == 0) {
        libc_strncpy(net_session_key, (void *)((u8 *)reply + 0x1C), 0x11);
    }
    if (net_reply_4_27_callback != NULL) {
        net_reply_4_27_callback(reply, net_reply_4_27_user_data[0]);
    }
    return 0x30;
}
