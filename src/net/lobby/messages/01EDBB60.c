/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "net_request.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x18];
    s32 f18;
};

s32 libc_strncpy(void *, void *, s32);
extern s32 D_001BC83C[];
extern s32 (*D_001BCA34)(void *, s32);

/* Reply handler: when the status word at +0x18 is 0, saves the 17-byte session key at +0x1C of
   the reply; then calls the registered callback. Returns 48, probably the size of the reply. */
s32 func_01EDBB60(s32 arg0, s32 arg1, s32 arg2, Type1 *reply) {
    if (reply->f18 == 0) {
        libc_strncpy(net_session_key, (void *)((u8 *)reply + 0x1C), 0x11);
    }
    if (D_001BCA34 != NULL) {
        D_001BCA34(reply, D_001BC83C[0]);
    }
    return 0x30;
}
