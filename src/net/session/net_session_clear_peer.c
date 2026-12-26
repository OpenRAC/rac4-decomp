/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct NetSession NetSession;
typedef struct NetPeer NetPeer;
struct NetSession {
    char _p0[0x19C];
    u16 peer_capacity;
};
struct NetPeer {
    s32 state;
    s32 first_link;
    s32 second_link;
    s32 first_link_up;
    s32 second_link_up;
    s32 peer_value;
    s32 uses_broadcast;
    s32 join_report_pending;
    s32 ready_replied;
    s16 f24;
    char _p26[0x2];
    char address[0x8];
    s32 port;
    s16 join_number;
    char received_sequences[0x8];
    char send_sequences[0x8];
    char _p46[0x2];
    s32 f48;
    void *pending_info_bits;
};

void libc_memset(void *, s32, s32);
void rt_address_clear(void *);

/* Resets every field of a peer record and its pending bit set. */
void net_session_clear_peer(NetSession *session, NetPeer *peer) {
    if (peer != NULL) {
        peer->state = 0;
        peer->first_link = 0;
        peer->second_link = 0;
        peer->first_link_up = 0;
        peer->second_link_up = 0;
        peer->peer_value = 0;
        peer->uses_broadcast = 0;
        peer->join_report_pending = 0;
        peer->ready_replied = 0;
        peer->f24 = 0;
        rt_address_clear(peer->address);
        peer->port = 0;
        peer->join_number = 0;
        libc_memset(peer->received_sequences, 0, 8);
        libc_memset(peer->send_sequences, 0, 8);
        peer->f48 = 0;
        libc_memset(peer->pending_info_bits, 0, ((u32)(session->peer_capacity + 0x1F) >> 5) * 4 + 4);
    }
}
