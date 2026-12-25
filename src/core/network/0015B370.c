#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 online_session_state[];
extern s32 func_0015A750(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void func_0015B808(void);
extern void func_0015C730(void);
extern u8 func_0015C770(void);
extern void func_0015E7A8(void);
extern s32 func_00161128(void);
extern u8 func_00161320(void);
extern void func_00161AE8(void);
extern s32 dme_leave(s32 arg0);
extern s32 net_get_session_key(s8 *arg0);
extern s32 func_01ED7590(void *);
extern s32 net_send_request_1_02(void *);

/* Reset-step of the `online_session_state` state machine: runs the setup calls, then moves state 0xA to 5. */
void func_0015B370(void) {
    s8 buf[0x80];

    if (func_00161320() != 0) {
        if (online_session_state[0x2D5] != 0) {
            func_0015B808();
            *(s32 *)(online_session_state + 0x60C) = 3;
            net_set_last_result(func_01ED7590(online_session_state + 0x490));
            net_get_last_result();
            *(s32 *)(buf + 0x78) = 0;
            buf[0x58] = 0;
            buf[0x18] = 0;
            net_get_session_key(buf);
            *(s32 *)(buf + 0x14) = func_00161128();
            net_set_last_result(net_send_request_1_02(buf));
            net_get_last_result();
        }
    }
    online_session_state[0x265] = 0;
    func_00161AE8();
    if (*(s32 *)online_session_state == 0xA) {
        dme_leave(*(s32 *)(online_session_state + 8));
        *(s32 *)online_session_state = 7;
        func_0015A750();
        online_session_state[0x250] = 0;
        *(s32 *)online_session_state = 5;
        online_session_state[0x251] = 0;
        if (func_0015C770() == 0) {
            *(s32 *)(online_session_state + 0x10) = -1;
        }
        *(s32 *)(online_session_state + 4) = 1;
        *(s32 *)(online_session_state + 8) = 0;
        *(s32 *)(online_session_state + 0x1C) = 0;
        *(s32 *)(online_session_state + 0x20) = 0;
        *(s32 *)(online_session_state + 0x3C) = 0;
        if (func_0015C770() == 0) {
            func_0015E7A8();
        }
        func_0015C730();
    }
}
