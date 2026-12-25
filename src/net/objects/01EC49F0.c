/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 rt_socket_ready(void *arg0, void *arg1);
extern s32 net_clock_get();
extern void func_01EC87E8(void *arg0);

/* Checks whether the session's socket has connected; if so resets the link timers and, in state
   2, sends the opening message and moves to state 0xC. */
s32 func_01EC49F0(u8 *session)
{
    s32 connected;
    s32 result;
    u32 i;
    s32 link;
    s32 *link_slot;

    connected = 0;
    result = rt_socket_ready(*(void **)(*(u8 **)(session + 0x9C) + 0x1C), &connected);
    if (result != 0) {
        return result;
    }
    if (connected != 0) {
        i = 0;
        link_slot = (s32 *)(session + 0x94);
        do {
            link = *link_slot++;
            if (link != 0) {
                net_clock_get(link + 0x20);
                net_clock_get(link + 0x28);
                net_clock_get(link + 0x34);
            }
            i++;
        } while (i < 2);
        if (*(s32 *)(session + 8) == 2) {
            func_01EC87E8(session);
            *(s32 *)(session + 8) = 0xC;
        }
    }
    return 0;
}
