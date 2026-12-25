#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern u16 D_002218F0[];
extern u8 D_0015D250[];
s32 net_send_request_1_c0(void *, void *, s32);
s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
void func_0015B558(s32);
s32 net_get_last_result(void);

/* PAL: from rac3-decomp's func_L39_006D5D68 */
s32 func_L00_00776038(u8 *arg0) {
    u16 buf[24];
    s32 ret = 1;
    if (arg0[0] != 0) {
        if (arg0[8] == 0) {
            buf[0] = D_002218F0[0];
            arg0[8] = ret;
            *(s32 *)(arg0 + 0xC) = func_0012FEB0(timer_get_ticks(), 0x24000);
            func_0015B558(net_send_request_1_c0(buf, D_0015D250, 0));
            if (net_get_last_result() != 0) {
                ret = 0;
            }
        }
    }
    return ret;
}
