/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 a; s32 b; s32 c; s32 d; s32 e; s32 f; } MessageAddress;
/* Returns a structure made of its six arguments; used as a message address. */
MessageAddress net_make_message_address(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    MessageAddress s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    s.e = e;
    s.f = f;
    return s;
}
