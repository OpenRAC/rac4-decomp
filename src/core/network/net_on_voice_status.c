#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 local_is_host[];
extern u8 *match_setup;

/* Receive handler: if this machine hosts, finds the sending client among the ten player slots
   and sets or clears its bit in the session's voice mask according to the payload word. Returns
   4, the message size. */
s32 net_on_voice_status(s32 a0, s32 a1, s32 sender, s32 *available) {
    s32 i;
    u8 *slot_clients;
    u8 *session;

    session = match_setup;
    if (local_is_host[0] != 0 && session != 0) {
        i = 0;
        slot_clients = session + 0x104;
        while (i < 10) {
            if (slot_clients[i] == sender) {
                s32 bit = 1 << sender;
                if (*available != 0) {
                    *(u16 *)(session + 0x1AC) |= bit;
                } else {
                    *(u16 *)(session + 0x1AC) &= ~bit;
                }
                break;
            }
            i++;
        }
    }
    return 4;
}
