/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void *net_media_get_session();
extern s32 net_clock_get(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
u16 *net_media_get_channel_talkers(void *, u8);
void media_packet_ring_reset(s32, void *, u16, u32);

/* Message handler for a talker grant: if it names the local client, sets the flag and starts its
   timer; otherwise records the member in a slot of the channel and resets the slot's buffer.
   Returns 8, or -1 without a session. */
s32 net_media_handle_talk_grant(u8 *conn, s32 arg1, s32 arg2, u8 *message) {
    u8 *media;
    u16 *talkers;
    u8 *slot;
    u8 *temp_a1;
    u16 temp_a2;
    u32 none;
    u32 bound;
    u32 slot_index;
    u32 i;

    media = net_media_get_session();
    if (media == NULL) {
        return -1;
    }
    if (*(s32 *)(message + 4) == *(s32 *)(conn + 0x404)) {
        *(s32 *)(media + 0x7C) = 1;
        ((s32 (*)(void *))net_clock_get)(media + 0x80);
        return 8;
    }
    talkers = net_media_get_channel_talkers(conn, *(u8 *)(message + 2));
    if (talkers != NULL) {
        slot_index = *(u32 *)(media + 0x14);
        none = slot_index;
        i = 0;
        bound = slot_index;
        for (; i < bound; i++) {
            if (*(u16 *)message == talkers[i]) {
                slot_index = none;
                break;
            }
            if (*(u16 *)message == *(u16 *)(*(u8 **)(media + 0x90) + i * 12 + 8)) {
                slot_index = i;
                break;
            }
            if (slot_index == none && talkers[i] == 0xFFFE) {
                slot_index = i;
            }
        }
        if (slot_index != none) {
            temp_a1 = *(u8 **)(media + 0x90);
            temp_a2 = *(u16 *)message;
            slot = (u8 *)(((slot_index * 3) << 2) + (u32)temp_a1);
            talkers[slot_index] = temp_a2;
            *(s16 *)(slot + 8) = -2;
            media_packet_ring_reset(*(s32 *)(slot + 4), temp_a1, temp_a2, i);
        }
    }
    return 8;
}
