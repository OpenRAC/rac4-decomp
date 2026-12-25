/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef void (*Fn)(s32, s32, s32, s32, s32, s32, u8 *);
typedef struct {
    char _p0[0xA0];
    s32 fA0;
    char _pA4[0x10];
    Fn fB4;
} Type1;
/* Passes a message of four header bytes and a payload to the session's callback, if one is set.
   Returns 0. */
s32 func_01EC6728(Type1 *session, s32 arg1, u8 *data, s32 size) {
    if (session->fB4 != NULL) {
        s32 a = data[0];
        s32 b = data[1];
        s32 c = data[2];
        s32 d = data[3];
        data += 4;
        session->fB4(session->fA0, a, b, c, d, size - 4, data);
    }
    return 0;
}
