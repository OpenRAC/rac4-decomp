/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x11C];
    s8 f11C;
};

s32 libc_strncmp(void *, s8 *, s32);
extern s8 D_00169CF8[];
extern s8 D_00169D10[];
extern s32 D_001BC8C4[];
extern s32 D_001BC8C8[];
extern s32 (*D_001BCABC)(void *, s32);
extern s32 (*D_001BCAC0)(void *, s32);

/* Handler for message 0x48 of class 1: compares its 21-byte id with two stored request ids,
   clears the matching one when the end flag is set and calls that request's callback. Returns
   the message size, 0x120 bytes. */
s32 net_handle_msg_1_48(s32 arg0, s32 arg1, s32 arg2, Type1 *message) {
    if (libc_strncmp(message, D_00169CF8, 0x15) == 0) {
        if (message->f11C != 0) {
            D_00169CF8[0] = 0;
        }
        if (D_001BCABC != NULL) {
            D_001BCABC(message, D_001BC8C4[0]);
        }
    } else if (libc_strncmp(message, D_00169D10, 0x15) == 0) {
        if (message->f11C != 0) {
            D_00169D10[0] = 0;
        }
        if (D_001BCAC0 != NULL) {
            D_001BCAC0(message, D_001BC8C8[0]);
        }
    }
    return 0x120;
}
