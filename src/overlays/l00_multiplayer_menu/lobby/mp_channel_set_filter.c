#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u16 f0;
    u8 pad2[0x16];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Type2;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern s32 func_01ED8278(void *, void *, s32);
extern s32 net_request_check_timeout(u8 *arg0, s32 arg1);
extern void func_0015D420(void);
extern u16 default_message_header[];
extern s32 D_172160[];
extern u8 *mp_session;

/* Sends a channel list filter (enable flag and four fields) and waits for the answer. Returns 0
   and records menu error 0x50 on failure, timeout or a refused status. */
s32 mp_channel_set_filter(u8 *channels, s32 enabled, s32 field1, s32 field2, s32 field3, s32 field4) {
    Type2 request;
    u8 *lobby;
    s32 success;

    request.f0 = default_message_header[0];
    request.f18 = field1;
    request.f1C = field2;
    request.f20 = field3;
    request.f24 = field4;
    lobby = mp_session;
    if (enabled != 0) {
        request.f28 = 1;
    } else {
        request.f28 = 0;
    }
    request.f2C = 0x20;
    channels[0xE4] = 1;
    lobby[0] = 1;
    *(s32 *)(lobby + 8) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(func_01ED8278(&request, func_0015D420, 0));
    success = 1;
    while (channels[0xE4] != 0) {
        if (net_get_last_result() != 0 || D_172160[0xB1] != 0) {
            *(s32 *)(lobby + 0x10) = 0x50;
            if (*(s32 *)(lobby + 0x14) == 0) {
                *(s32 *)(lobby + 0x14) = 0x50;
            }
            success = 0;
            break;
        }
        lobby[0x1C] = 1;
        func_0015A050();
        lobby[0x1C] = 0;
        if (net_request_check_timeout(lobby, 1) == 0) {
            success = 0;
            break;
        }
    }
    lobby[0] = 0;
    channels[0xE4] = 0;
    if (success != 0 && *(s32 *)(channels + 0xE8) != 0) {
        *(s32 *)(lobby + 0x10) = 0x50;
        if (*(s32 *)(lobby + 0x14) == 0) {
            *(s32 *)(lobby + 0x14) = 0x50;
        }
        success = 0;
    }
    return success;
}
