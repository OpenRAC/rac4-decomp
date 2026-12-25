/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; char _pC[0x44]; } Slot_50;
typedef struct { char _p0[0x184]; Slot_50 *slots; char _p188[0x14]; u16 f19C; char _p19E[0x46]; s32 f1E4; } Conn_1e8;
extern void func_01EC2268(u32 *);
extern void func_01EC2280(s32, u32);
/* When flag +0x1E4 is set, gives every linked peer's connection a quarter of the value
   func_01EC2268 returns, through func_01EC2280. */
s32 func_01EBCEE0(Conn_1e8 *session) {
    u32 value;
    Slot_50 *peer;
    s32 i = 0;
    if (session->f1E4 != 0) {
        func_01EC2268(&value);
        peer = session->slots;
        value >>= 2;
        for (; i < session->f19C; i++, peer++) {
            if (peer->f4 != 0) {
                func_01EC2280(peer->f4, value);
            } else if (peer->f8 != 0) {
                func_01EC2280(peer->f8, value);
            }
        }
    }
    return 0;
}
