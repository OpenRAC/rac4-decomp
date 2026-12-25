/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x1E4]; s32 f1E4; } Obj;
s32 func_01EC2268(u32 *, s32);
s32 func_01EC2280(s32, u32);
/* When flag +0x1E4 is set, gives connection link a quarter of the value func_01EC2268 returns,
   through func_01EC2280. */
s32 func_01EBCF88(Obj *session, s32 link) {
    u32 value;
    if (session->f1E4 != 0) {
        func_01EC2268(&value, link);
        value >>= 2;
        func_01EC2280(link, value);
    }
    return 0;
}
