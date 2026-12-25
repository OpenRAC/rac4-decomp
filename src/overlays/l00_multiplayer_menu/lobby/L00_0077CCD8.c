#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u16 D_00221928[];
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 net_send_request_4_2d(u8 *obj, s32 arg1, s32 arg2);
extern void func_0015D7C8(void);

// Builds a small record from the stored halfword and reports whether the follow-up call returned zero.
s32 func_L00_0077CCD8(s32 arg0, s32 arg1) {
    u8 buf[32];

    *(u16 *)buf = D_00221928[0];
    *(s32 *)(buf + 0x18) = arg1;
    net_set_last_result(net_send_request_4_2d(buf, (s32)func_0015D7C8, 0));
    return net_get_last_result() == 0;
}
