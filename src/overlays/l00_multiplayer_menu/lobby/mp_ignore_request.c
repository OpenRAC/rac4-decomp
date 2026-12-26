#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u16 mp_ignore_message_header[];
extern u8 mp_ignore_request_reply[];
s32 net_send_request_1_c0(void *, void *, s32);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
void net_set_last_result(s32);
s32 net_get_last_result(void);

/* from rac3-decomp's func_L39_006D5D68 */
s32 mp_ignore_request(void *arg0) {
    u16 buf[24];
    s32 ret = 1;
    if (*(u8 *)arg0 != 0) {
        if (*(u8 *)((u8 *)arg0 + 8) == 0) {
            buf[0] = mp_ignore_message_header[0];
            *(u8 *)((u8 *)arg0 + 8) = ret;
            *(s32 *)((u8 *)arg0 + 0xC) = (s32) func_0012FEB0(timer_get_ticks(), 0x24000);
            net_set_last_result(net_send_request_1_c0(buf, mp_ignore_request_reply, 0));
            if (net_get_last_result() != 0) {
                ret = 0;
            }
        }
    }
    return ret;
}
