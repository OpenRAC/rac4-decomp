/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"
#include "names/net.h"

extern s32 net_clock_get(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern void net_clock_elapsed_ms(void);
extern s32 net_link_send_data(s32 arg0, s32 arg1, s32 arg2, u32 *arg3);

/* Sends the whole buffer on the link, repeating partial sends. Returns 0xCB25 when the timeout
   in milliseconds passes. */
s32 net_link_send_all(s32 link, s32 data, s32 size, u32 timeout_ms) {
    u32 timer[4];
    s32 sent;
    u32 elapsed;
    s32 cursor;
    s32 remaining;
    s32 status;

    remaining = size;
    cursor = data;
    elapsed = 0;
    sent = 0;
    ((void (*)(void *, s32, s32, u32))net_clock_get)(timer, data, size, timeout_ms);
    do {
        status = net_link_send_data(link, cursor, remaining, (u32 *)&sent);
        if (status != 0) {
            return status;
        }
        remaining -= sent;
        cursor += sent;
        ((void (*)(void *, u32 *))net_clock_elapsed_ms)(timer, (u32 *)&elapsed);
        if (timeout_ms < elapsed) {
            return 0xCB25;
        }
    } while (remaining != 0);
    return 0;
}
