/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct CbObj {
    u8 pad0[0x24];
    void (*f24)(s32, s32, u8 *);
} CbObj;

typedef struct Msg42 {
    u8 f0[2];
    u8 f2[0x40];
} Msg42;

extern CbObj *net_callbacks;

/* Passes the 0x40 bytes of a join message to the callback at +0x24, when the callbacks are set.
   Returns 0. */
s32 net_session_on_join_data(s32 arg0, s32 arg1, Msg42 *message) {
    Msg42 msg;

    if (net_callbacks != 0) {
        msg = *message;
        net_callbacks->f24(-1, 0, msg.f2);
    }
    return 0;
}
