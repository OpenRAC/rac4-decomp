/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "common.h"
#include "names/net.h"

extern s32 net_connection_send_acks(s32 a0, u8 *a1);

/* Adds sequence number sequence to the connection's acknowledgment list unless it is there; when the
   list is full (0x200), sends the list instead. Returns 3 without a list. */
s32 net_connection_add_ack(s32 endpoint, u8 *connection, s32 sequence) {
    u16 *acks;
    u32 i;

    sequence &= 0xFFFF;
    acks = *(u16 **)(connection + 0x84);
    if (acks == 0) {
        return 3;
    }
    i = 0;
    while (i < acks[0]) {
        if (acks[i + 1] == sequence) {
            return 0;
        }
        i++;
    }
    if (acks[0] < 0x200) {
        *(u16 *)((u8 *)acks + (acks[0] << 1) + 2) = sequence;
        acks[0] = acks[0] + 1;
    } else {
        return net_connection_send_acks(endpoint, connection);
    }
    return 0;
}
