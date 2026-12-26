/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 first_connection; s32 second_connection; char _pC[0x44]; } NetPeerSlot;
typedef struct { char _p0[0x184]; NetPeerSlot *slots; char _p188[0x14]; u16 capacity; char _p19E[0x46]; s32 quarter_windows; } NetPeerGroup;
extern void func_01EC2268(u32 *);
extern void func_01EC2280(s32, u32);
/* When flag +0x1E4 is set, gives every linked peer's connection a quarter of the value
   func_01EC2268 returns, through func_01EC2280. */
s32 func_01EBCEE0(NetPeerGroup *session) {
    u32 value;
    NetPeerSlot *peer;
    s32 i = 0;
    if (session->quarter_windows != 0) {
        func_01EC2268(&value);
        peer = session->slots;
        value >>= 2;
        for (; i < session->capacity; i++, peer++) {
            if (peer->first_connection != 0) {
                func_01EC2280(peer->first_connection, value);
            } else if (peer->second_connection != 0) {
                func_01EC2280(peer->second_connection, value);
            }
        }
    }
    return 0;
}
