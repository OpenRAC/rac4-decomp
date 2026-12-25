/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x11C];
    s8 f11C;
};

extern s32 D_00169D28;
extern s32 D_001BC918;
extern s32 (*D_001BCB10)(void *, s32);

/* Handler for message 0xC9 of class 1: sets bit 2 of the status flags when the end flag is 1,
   then passes the message to the application's callback. Returns the message size, 0x120 bytes. */
s32 net_handle_msg_1_c9(s32 arg0, s32 arg1, s32 arg2, Type1 *message) {
    if (message->f11C == 1) {
        D_00169D28 |= 2;
    }
    if (D_001BCB10 != NULL) {
        D_001BCB10(message, D_001BC918);
    }
    return 0x120;
}
