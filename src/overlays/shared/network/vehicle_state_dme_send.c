#include "common.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dme_send_app(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);
extern u8 online_session_state_short[];
extern s32 vehicle_state_message_id[];

// Pass the message at arg0 to `dme_send_app` when the +0x258 word of `online_session_state_short` is zero; the size is 0x12 when bit 2 of the first byte is set, else 0x18.
void vehicle_state_dme_send(u8 *arg0) {
    u8 *base = online_session_state_short;
    s32 size = 0x18;
    s32 flag = arg0[0] & 4;

    if (flag) {
        size = 0x12;
    }
    if (*(s32 *)(base + 0x258) == 0) {
        dme_send_app(base[0x7F8], *(s32 *)(base + 8), -1, vehicle_state_message_id[0], size, arg0);
    }
}
