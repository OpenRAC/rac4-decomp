/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct RoomSlotMessage {
    s32 slot_number;
    u8 x4;
    u8 x5;
    u8 queued_value;
    u8 pad7[0x19];
} RoomSlotMessage;

extern u8 *D_L00_0021E070;
extern s32 mp_room_slot_message_type;
extern s32 online_session_state_pal[];

extern void dme_send_app(s32, s32, s32, s32, s32, RoomSlotMessage *);

/* Same code as `mp_room_flush_slot_messages`: when a room exists and the network-state byte at 0x250 is set,
   walks slots 1 to 9 and, for each with a pending entry (not -1), sends a 0x20-byte app message
   holding the slot number and its queued byte, unless the word at 0x258 is set, then clears the
   entry. */
void mp_two_list_screen_flush_slot_messages(void) {
    RoomSlotMessage m;
    s32 *g;
    s32 i;
    s32 t;

    if (D_L00_0021E070 != 0) {
        g = online_session_state_pal;
        t = *(u8 *)&g[0x94];
        if (t != 0) {
            for (i = 1; i < 10; i++) {
                if (online_session_state_pal[i + 0x191] != -1) {
                    m.queued_value = online_session_state_pal[i + 0x19B];
                    m.slot_number = i;
                    m.x5 = 0;
                    m.x4 = 0;
                    t = online_session_state_pal[0x96];
                    if (t == 0) {
                        dme_send_app(*(u8 *)&online_session_state_pal[0x1FE] | 0x50, online_session_state_pal[2], online_session_state_pal[i + 0x191], mp_room_slot_message_type, 0x20, &m);
                    }
                    online_session_state_pal[i + 0x191] = -1;
                }
            }
        }
    }
}
