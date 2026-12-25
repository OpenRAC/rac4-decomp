/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; } A8;
typedef struct { u8 b[4]; } Buf4;
typedef struct { s32 f0; char _p4[0x18]; A8 f1C; s32 f24; char _p28[4]; s32 f2C[3]; s32 f38; } Obj;
extern s32 rt_socket_send_to(s32, A8, s32, Buf4 *, s32, s32 *);
extern s32 net_clock_elapsed_ms(s32 *, u32 *);
extern void net_clock_read(s32 *);
/* When the word at +0x38 is set and more than 5000 ms have passed, sends another 4-byte packet
   to the stored address and restarts the timer. Returns 0. */
s32 func_01EC2960(Obj *query) {
    Buf4 buf;
    u32 elapsed;
    s32 sent = 0;
    if (query->f38 != 0) {
        net_clock_elapsed_ms(query->f2C, &elapsed);
        if (elapsed > 5000) {
            buf.b[3] = 0xD4;
            rt_socket_send_to(query->f0, query->f1C, query->f24, &buf, 4, &sent);
            net_clock_read(query->f2C);
        }
    }
    return 0;
}
