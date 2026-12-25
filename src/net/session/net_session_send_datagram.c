#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

s32 func_01EBECA0(s32, Type1);                       /* extern */

/* Forwards the object's first field and an 8-byte value to func_01EBECA0; 2 if null. */
s32 net_session_send_datagram(s32 *session, Type1 address) {
    s32 result;

    result = 2;
    if (session != 0) {
        result = func_01EBECA0(*session, address);
    }
    return result;
}
