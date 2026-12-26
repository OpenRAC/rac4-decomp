/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u8 f0[0x5C]; u16 peer_id; } NetConnection;
/* Clears the output and copies the context halfword when available. */
s32 func_01EBDEF0(NetConnection *arg0, u16 *arg1) {
    *arg1 = 0;
    if (arg0 == NULL) return 0xD2F3;
    *arg1 = arg0->peer_id;
    return 0;
}
