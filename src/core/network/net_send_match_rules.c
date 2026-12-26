#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 online_session_state[];
extern s32 net_match_rules_message_type;
extern u8 local_match_rules_short[];
extern void dme_send_app(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);
/* Calls `dme_send_app` with the flags byte of `online_session_state` when the word at 0x258 is zero. */
void net_send_match_rules(s32 arg0) {
    u8 *base;

    base = online_session_state;
    if (*(s32 *)(base + 0x258) == 0) {
        dme_send_app(base[0x7F8] | 0x40, *(s32 *)(base + 8), arg0, net_match_rules_message_type, 0x58, local_match_rules_short);
    }
}
